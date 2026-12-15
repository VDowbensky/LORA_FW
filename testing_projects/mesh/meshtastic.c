#include "meshtastic.h"
#include "menu.h"

uint16_t meshtastic_buildTx(uint8_t channel_hash,uint32_t to,MeshPortNum_t portnum,const uint8_t *payload, uint16_t payload_len,bool want_ack,bool ok_to_mqtt,uint8_t *out,uint8_t tx_hop_limit);

//extern meshtastic_pkt_t rxmessage;
extern rxpacketstatus_t pktstatus;

bool try_decrypt_payload(void);
uint8_t portnum;
bool decrypted = false;
bool decoded = false;



MeshRxPacket_t rx_packet;
MeshData_t MeshData;

MeshPosition_t position;
MeshUser_t userinfo;
MeshDeviceMetrics_t devicemetrics;
MeshTelemetry_t telemetry;
MeshTextMessage_t textmessage;

MeshRouting_t meshrouting;

MeshCryptoKey_t CryptoKey  = 
{
	//.bytes = {0},
	//.bytes = {0xd4,0xf1,0xbb,0x3a,0x20,0x29,0x07,0x59,0xf0,0xbc,0xff,0xab,0xcf,0x4e,0x69,0x01}, //default
	.bytes = {0x5C,0xE2,0xCF,0x64,0x74,0xD6,0xCC,0x78,0x32,0x90,0x9C,0x59,0xDE,0x99,0xE3,0xD7,0x49,0x8C,0x25,0xDA,0xFC,0x82,0x58,0x1B,0x96,0xC3,0x46,0x2D,0x42,0x2F,0x77,0x5C},//LongFastUA
	.length = 32     // 0 = no encryption, 16 = AES-128, 32 = AES-256, -1 = invalid
};

static const MeshCryptoKey_t DefaultKey = 
{
	.bytes = {0xd4,0xf1,0xbb,0x3a,0x20,0x29,0x07,0x59,0xf0,0xbc,0xff,0xab,0xcf,0x4e,0x69,0x01},
	.length = 16
};

void decode_meshtastic_packet(void)
{
	meshParsePacket(radio_rxbuffer,rxlen,&rx_packet); 
  rx_packet.rssi = pktstatus.rssi_pkt;
  rx_packet.snr  = pktstatus.snr_pkt;
	rx_packet.payload_len = rxlen - 16;
	decrypted = false;
	decoded = false;
	//decrypt and decode payload here
	//PKI decrypt first, then channel decrypt. If not decrypted - route 
	decrypted = meshDecrypt(&CryptoKey,rx_packet.from,rx_packet.id,rx_packet.payload,rx_packet.payload_len);
	if(decrypted)
	{
		decoded = meshDecodeData(rx_packet.payload,rx_packet.payload_len,&MeshData);
		if(decoded)
		{
			decoded = true;
			switch(MeshData.portnum)
			{
				case PORT_TEXT_MESSAGE:
				{
					meshDecodeTextMessage(MeshData.payload,MeshData.payload_len,&textmessage);
					break;
				}
				case PORT_POSITION:
				{
					meshDecodePosition(MeshData.payload,MeshData.payload_len,&position); //???
					break;
				}
				case PORT_NODEINFO:
				{
					meshDecodeUser(MeshData.payload,MeshData.payload_len,&userinfo); //???
					break;
				}
				case PORT_ROUTING:
				{
					meshDecodeRouting(MeshData.payload,MeshData.payload_len,&meshrouting);
					break;
				}
				case PORT_ADMIN:
				{
					break;
				}
				case PORT_WAYPOINT:
				{
					break;
				}
				case PORT_TELEMETRY:
				{
					meshDecodeTelemetry(MeshData.payload,MeshData.payload_len,&telemetry);
					break;
				}
				case PORT_TRACEROUTE:
				{
					break;
				}
				case PORT_NEIGHBORINFO:
				{
					break;
				}
				case PORT_UNKNOWN:
				default:
				break;
			}
		}
	}
}

void print_meshtastic_packet(void)
{
	if(crc_error) 
	{
		//crc_error = false;
		printf("FERR: ");
	}
	else printf("RPCK: ");
	printf("RSSI_PKT=%.1f,RSSI_SIGN=%.1f,SNR=%.1f\r\n",pktstatus.rssi_pkt,pktstatus.signal_rssi_pkt,pktstatus.snr_pkt);
	printf("Destination ID: 0x%08X\r\n",rx_packet.to);
	printf("Sender ID: 0x%08X\r\n",rx_packet.from);
	printf("Packet ID: 0x%08X\r\n",rx_packet.id);
	//flags
	printf("Hop start: %d\r\n",rx_packet.hop_start);
	printf("Hop limit: %d\r\n",rx_packet.hop_limit);
	printf("Channel hash: 0x%02X\r\n",rx_packet.channel_hash);
	printf("Relay node: 0x%02X\r\n",rx_packet.relay_node);
	printf("Want ack: ");
	if(rx_packet.want_ack) printf("Yes\r\n");
	else printf("No\r\n");
	printf("MQTT: ");
	if(rx_packet.via_mqtt) printf("Yes\r\n");
	else printf("No\r\n");
	printf("Payload: %d\r\n",rx_packet.payload_len);
	if(decrypted)
	{
		printf("DECRYPTED: YES\r\n");
		printf("PORTNUM: %d\r\n",MeshData.portnum);
		if(decoded)
		{
			//printf("PORTNUM: %d\r\n",MeshData.portnum);
			switch(MeshData.portnum)
			{
				case PORT_TEXT_MESSAGE:
				printf("%s",textmessage.buf);
				break;
				
				case PORT_POSITION:
				{
					printf("Lat:%f,Long:%f,Alt:%d\r\n",
					position.latitude_i/10000000.0f,position.longitude_i/10000000.0f,position.altitude);
					break;
				}
				case PORT_NODEINFO:
				{
					printf("%s,%s,%s,HW=%d,",userinfo.id,userinfo.long_name,userinfo.short_name,userinfo.hw_model);
					//role
					switch(userinfo.role)
					{
						case MESHTASTIC_ROLE_CLIENT:
						printf("CLIENT");
						break;
						case MESHTASTIC_ROLE_CLIENT_MUTE:
						printf("CLIENT_MUTE");
						break;
						case MESHTASTIC_ROLE_ROUTER:
						printf("ROUTER");
						break;
						case MESHTASTIC_ROLE_ROUTER_CLIENT:
						printf("ROUTER_CLIENT");
						break;
						case MESHTASTIC_ROLE_REPEATER:
						printf("REPEATER");
						break;
						case MESHTASTIC_ROLE_TRACKER:
						printf("TRACKER");
						break;
						case MESHTASTIC_ROLE_SENSOR:
						printf("SENSOR");
						break;
						case MESHTASTIC_ROLE_TAK:
						printf("TAK");
						break;
						case MESHTASTIC_ROLE_CLIENT_HIDDEN:
						printf("CLIENT_HIDDEN");
						break;
						case MESHTASTIC_ROLE_LOST_AND_FOUND:
						printf("LOST_AND_FOUND");
						break;
						case MESHTASTIC_ROLE_TAK_TRACKER:
						printf("TAK_TRACKER");
						break;
						case MESHTASTIC_ROLE_ROUTER_LATE:
						printf("ROUTER_LATE");
						break;
						case MESHTASTIC_ROLE_CLIENT_BASE:
						printf("CLIENT_BASE");
						break;
						default:
						printf("UNKNOWN");	
						break;
					}
					printf("\r\n");
					printf("MAC ADDR: ");
					if(userinfo.has_macaddr)
					{
						for(uint8_t i = 0; i < 6; i++) printf("%02X",userinfo.macaddr[i]);
					}
					else printf("NONE");
					printf("\r\n");
					printf("PUB_KEY: ");
					if(userinfo.public_key_len > 0)
					{
						for(uint8_t i = 0; i < userinfo.public_key_len; i++) printf("%02X",userinfo.public_key[i]);
					}
					else printf("NONE");
					printf("\r\n");
					if(userinfo.is_licensed) printf("Licensed: Yes, ");
					else printf("Licensed: No, ");
					if(userinfo.is_unmessagable) printf("Unmessageable: Yes\r\n");
					else printf("Unmessageable: No\r\n");
	//				printf("Role: ");
	//				switch(userinfo.role)
	//				{
	//					case 
	//				}
		//uint8_t  public_key[32]; //                        (bytes, field 8)
		//uint8_t  public_key_len;
					break;
				}
				case PORT_TELEMETRY:
				{
					uint32_t days,hours,mins,secs;
					uint32_t tmp;
					printf("Batt=%d%%,V=%.2f,ChUtil=%.2f,AirUtil=%.2f\r\n",telemetry.device_metrics.battery_level,telemetry.device_metrics.voltage,telemetry.device_metrics.channel_utilization,
								telemetry.device_metrics.air_util_tx);
					days = telemetry.device_metrics.uptime_seconds / 86400;
					tmp = telemetry.device_metrics.uptime_seconds % 86400;
					hours = tmp / 3600;
					tmp = tmp % 3600;
					mins = tmp / 60;
					secs = tmp % 60;
					printf("Uptime:%dd %dh %dm %ds\r\n",days,hours,mins,secs);
					break;
				}
					
				case PORT_ROUTING:
				{
					if(meshrouting.has_error) printf("Routing: ERROR %d\r\n",meshrouting.error);
					else printf("Routing: OK\r\n");
					break;
				}

				case PORT_ADMIN:
				case PORT_WAYPOINT:
				case PORT_TRACEROUTE:
				case PORT_NEIGHBORINFO:
				case PORT_UNKNOWN:
				default:
				printf("UNKNOWN MESSAGE\r\n");
				break;
			}
		}
		else
		{
			for(uint8_t i = 0; i < rx_packet.payload_len; i++) printf("0x%02X,",rx_packet.payload[i]);
			printf("\r\n");
		}
	}
	else
	{
		printf("DECRYPTED: NO\r\n");
		for(uint8_t i = 0; i < rx_packet.payload_len; i++) printf("0x%02X,",rx_packet.payload[i]);
		printf("\r\n");
	}
#if OLED_ENABLED
	if(!menu_mode)
	{
		SSD1306_Clear(0);
		if(crc_error) sprintf(strbuffer,"FERR:%.1f",pktstatus.snr_pkt);
		else sprintf(strbuffer,"RPCK:%.1f",pktstatus.snr_pkt);
		GUI_ShowString(0,0,strbuffer,8,1);
		sprintf(strbuffer,"RSSI:%.1f,%.1f",pktstatus.rssi_pkt,pktstatus.signal_rssi_pkt);
		GUI_ShowString(0,8,strbuffer,8,1);
		sprintf(strbuffer,"SEND:0x%08X",rx_packet.from);
		GUI_ShowString(0,16,strbuffer,8,1);
		sprintf(strbuffer,"DEST:0x%08X",rx_packet.to);
		GUI_ShowString(0,24,strbuffer,8,1);
		sprintf(strbuffer,"PKT:0x%08X",rx_packet.id);
		GUI_ShowString(0,32,strbuffer,8,1);
		sprintf(strbuffer,"S:%d,L:%d,H:0x%02X,R:0x%02X",rx_packet.hop_start,rx_packet.hop_limit,rx_packet.channel_hash,rx_packet.relay_node);
		GUI_ShowString(0,40,strbuffer,8,1);
		sprintf(strbuffer,"WantAck:%d,MQTT:%d",rx_packet.want_ack,rx_packet.via_mqtt);
		GUI_ShowString(0,48,strbuffer,8,1);
		sprintf(strbuffer,"Payload: %d",rx_packet.payload_len);
		GUI_ShowString(0,56,strbuffer,8,1);
	}
#endif
	crc_error = false;
}


//uint16_t meshtastic_buildTx(uint8_t channel_idx,uint32_t to,MeshPortNum_t portnum,const uint8_t *payload, uint16_t payload_len,bool want_ack,bool ok_to_mqtt,uint8_t *out,uint8_t tx_hop_limit)
uint16_t meshtastic_buildTx(uint8_t channel_hash,uint32_t to,MeshPortNum_t portnum,const uint8_t *payload, uint16_t payload_len,bool want_ack,bool ok_to_mqtt,uint8_t *out,uint8_t tx_hop_limit)
{
  // Note: ROLE_CLIENT_MUTE only suppresses rebroadcasting others' packets,
  // not originating our own. Relay filtering happens in the RX path.
  uint8_t data_buf[240];
  uint16_t data_len = meshEncodeData(data_buf,sizeof(data_buf),portnum,payload,payload_len,false,ok_to_mqtt);
  if (data_len == 0) return 0;
  // Encrypt with channel PSK
  uint32_t pkt_id = txpacketnumber;
	if(!meshEncrypt(&CryptoKey,radioconfig.id,pkt_id,data_buf,data_len)) return 0;
  // Build frame — hop_start always equals hop_limit for originating packets
  // via_mqtt=false: we never originate from MQTT (via_mqtt means "came from MQTT")
  uint8_t hop_limit = tx_hop_limit & 0x07;  // clamp to 3-bit field
  uint8_t hop_start = hop_limit;
  return meshBuildPacket(out,to,radioconfig.id, pkt_id,hop_limit, hop_start,want_ack,false,  // via_mqtt=false always
                          channel_hash,0,0,  // next_hop, relay_node
                          data_buf, data_len);
}

void meshtastic_build_text_message(const char *msg)
{
	txlen = meshtastic_buildTx(0x62,0xffffffff,PORT_TEXT_MESSAGE,(uint8_t*)&msg[0],strlen(msg),false,false,radio_txbuffer,7);
}
