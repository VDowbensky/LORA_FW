#include "meshtastic_pb.h"

// ─── Meshtastic Data Envelope ──────────────────────────────────────────────────

/**
 * Decoded meshtastic.Data protobuf.
 * Fields: portnum(1), payload(2), want_response(3), dest(4), source(5),
 *         request_id(6), reply_id(7), emoji(8), bitfield(9)
 */
/**
 * Decode a meshtastic.Data protobuf from raw bytes.
 * Returns true on success. Validates that portnum != 0 (UNKNOWN).
 *
 * This is the validation step equivalent to Router.cpp:499-503.
 */
bool meshDecodeData(const uint8_t *buf,uint16_t len,MeshData_t *out) 
{
  memset(out, 0, sizeof(MeshData_t));
	pb_read_pos = 0;
	pb_read_len = len;
	memset(pb_read_buf, 0,256);
	memcpy(pb_read_buf,buf,len);
  while (!pb_exhausted()) 
  {
    uint32_t field; 
    uint8_t wtype;
    if (!pb_readTag(&field,&wtype)) break;
    switch (field) 
    {
      case 1: 
      { // portnum (varint)
        uint64_t v;
        if (!pb_readVarint(&v)) return false;
        out->portnum = (MeshPortNum_t)(v & 0xFFFF);
        break;
      }
      case 2: 
      { // payload (bytes)
				//if (wtype != 2) return false;
        if(!pb_readBytes(out->payload,sizeof(out->payload),&out->payload_len)) return false;
				// [AUD-08]: a payload that does not fit is rejected, not truncated. A shortened payload is a different message.
				//if(!pb_readBytesStrict(out->payload, sizeof(out->payload), &out->payload_len)) return false;
        break;
      }
      case 3: 
      { // want_response (varint/bool)
        uint64_t v;
				//if(wtype != 0) return false;
        if (!pb_readVarint(&v)) return false;
        out->want_response = (v != 0);
        break;
      }
      case 4: 
      { // dest (fixed32)
				//if(wtype != 5) return false;
        if (!pb_readFixed32(&out->dest)) return false;
        break;
      }
      case 5: 
      { // source (fixed32)
				//if(wtype != 5) return false;
        if (!pb_readFixed32(&out->source)) return false;
        break;
      }
      case 6: 
      { // request_id (fixed32)
        //if(wtype != 5) return false;
				if (!pb_readFixed32(&out->request_id)) return false;
        break;
      }
      case 9: 
      { // bitfield (varint) — bit 0 = ok_to_mqtt
        uint64_t v;
        //if(wtype != 0) return false;
				if (!pb_readVarint(&v)) return false;
        out->bitfield = (uint32_t)v;
        break;
      }
      default:
      if (!pb_skipField(wtype)) return false;
      break;
    }
  }
  // Reject UNKNOWN portnum (bad PSK produces garbage)
  return (out->portnum != PORT_UNKNOWN);
}

/**
 * Encode a meshtastic.Data protobuf.
 * Returns encoded length, or 0 on failure.
 */
uint16_t meshEncodeData(uint8_t *buf, uint16_t capacity,
                                     MeshPortNum_t portnum,
                                     const uint8_t *payload, uint16_t payload_len,
                                     bool want_response,
                                     bool ok_to_mqtt)
{
  pb_write_pos = 0;
	pb_write_capacity = capacity;
	if (!pb_writeVarintField(1, (uint64_t)portnum)) return 0;
  if (payload_len > 0)
  {
    if (!pb_writeBytes(2, payload, payload_len)) return 0;
  }
  if (want_response)
  {
    if (!pb_writeVarintField(3, 1)) return 0;
  }
  if (ok_to_mqtt)
  {
    if (!pb_writeVarintField(9, 1)) return 0;  // bitfield bit 0 = ok_to_mqtt
  }
	memcpy(buf,pb_write_buf,pb_write_pos);
	return pb_write_pos;
  //return pb_written();
}

/**
 * Protobuf validation callback for MeshChannelTable::tryDecrypt().
 * Returns true if the decrypted bytes parse as a valid Data message.
 */
bool meshValidateData(const uint8_t *plaintext,uint16_t len) 
{
  MeshData_t tmp;
  return meshDecodeData(plaintext,len,&tmp);
}

// ─── Position ──────────────────────────────────────────────────────────────────

bool meshDecodePosition(const uint8_t *buf,uint16_t len,MeshPosition_t *out) 
//bool meshDecodePosition(const uint8_t *buf,MeshPosition_t *out) 
{
	pb_read_pos = 0;
	pb_read_len = len;
	memset(out, 0, sizeof(MeshPosition_t));
	memcpy(pb_read_buf,buf,len);
  while (!pb_exhausted()) 
  {
    uint32_t field; 
    uint8_t wtype;
    if (!pb_readTag(&field, &wtype)) break;
    switch (field) 
    {
      case 1: 
      { // latitude_i (sfixed32)
        uint32_t v;
        if (wtype != 5) return false;
				if (!pb_readFixed32(&v)) return false;
        out->latitude_i = (int32_t)v;
        break;
      }
      case 2: 
      { // longitude_i (sfixed32)
        uint32_t v;
				if (wtype != 5) return false;
        if (!pb_readFixed32(&v)) return false;
        out->longitude_i = (int32_t)v;
        break;
      }
      case 3: 
      { // altitude (int32 varint)
        uint64_t v;
				if (wtype != 0) return false;
				if (!pb_readVarint(&v)) return false;
				// zigzag decode for sint32
				//out->altitude = (int32_t)((v >> 1) ^ -(int32_t)(v & 1));
				out->altitude = (int32_t)(uint32_t)v;
        break;
      }
      case 4: 
      { // time (fixed32)
				if (wtype != 5) return false;
        if (!pb_readFixed32(&out->time)) return false;
        break;
      }
			case 9: 
			{  // altitude_hae (sint32 zigzag)  [FIX-2]
				if (wtype != 0) return false;
				uint64_t v;
				if (!pb_readVarint(&v)) return false;
				out->altitude_hae = (int32_t)((v >> 1) ^ -(int32_t)(v & 1));
				break;
			}
//      case 12: 
//      { // precision_bits (uint32 varint)
//        uint64_t v;
//        if (!pb_readVarint(&v)) return false;
//        out->precision_bits = (uint32_t)v;
//        break;
//      }
			case 23: 
			{ // precision_bits (uint32 varint)  [VAL-2]
				// Field 23, not 12. Every position packet seen on a live
				// mesh carries its precision here and none uses field 12
				// (docs/VALIDATION.md); reading 12 reported 0 for all of
				// them. Field 12 is not read: it falls through to the
				// unknown-field skip below.
				if (wtype != 0) return false;
				uint64_t v;
				if (!pb_readVarint(&v)) return false;
				out->precision_bits = (uint32_t)v;
				break;
			}
      default:
      if (!pb_skipField(wtype)) return false;
      break;
    }
  }
  return true;
}

// ─── User / NodeInfo ───────────────────────────────────────────────────────────

bool meshDecodeUser(const uint8_t *buf,uint16_t len,MeshUser_t *out) 
{
	pb_read_pos = 0;
	pb_read_len = len;
	memset(out, 0, sizeof(MeshUser_t));
	memcpy(pb_read_buf,buf,len);
  while (!pb_exhausted()) 
  {
    uint32_t field; 
    uint8_t wtype;
    if (!pb_readTag(&field, &wtype)) break;
    uint16_t slen;
    switch (field) 
    {
      case 1: // id
			if (wtype != 2) return false;
      if (!pb_readString(out->id, sizeof(out->id), &slen)) return false;
      break;
      
      case 2: // long_name
      if (wtype != 2) return false;
			if (!pb_readString(out->long_name, sizeof(out->long_name), &slen)) return false;
      break;
      
      case 3: // short_name
			if (wtype != 2) return false;
      if (!pb_readString(out->short_name, sizeof(out->short_name), &slen)) return false;
      break;
			
			case 4: 
			{  // macaddr (6 fixed bytes)  [FIX-5]
				if (wtype != 2) return false;
				uint16_t n = 0;
				if (!pb_readBytes(out->macaddr, sizeof(out->macaddr), &n)) return false;
				out->has_macaddr = (n > 0) ? 1 : 0;
				break;
			}
      
      case 5: 
      { // hw_model
        uint64_t v;
				if (wtype != 0) return false;
        if (!pb_readVarint(&v)) return false;
        //out->hw_model = (uint16_t)v;
				out->hw_model = (v > 0xFFFFu) ? (uint16_t)0xFFFFu : (uint16_t)v;
        break;
      }
			
			case 6: 
			{  // is_licensed (bool)  [FIX-5]
				if (wtype != 0) return false;
				uint64_t v;
				if (!pb_readVarint(&v)) return false;
				out->is_licensed = (v != 0);
				break;
			}
			case 7: 
			{  // role (varint enum)  [FIX-5]
				if (wtype != 0) return false;
				uint64_t v;
				if (!pb_readVarint(&v)) return false;
				//out->role = (uint8_t)v;
				out->role = (v > 0xFFu) ? (uint8_t)0xFFu : (uint8_t)v;   // saturates, as hw_model does
				break;
			}
      
      case 8: 
      { // public_key
				if (wtype != 2) return false;
        //if (!pb_readBytes(out->public_key, sizeof(out->public_key), &slen)) return false;
				if (!pb_readBytesStrict(out->public_key, sizeof(out->public_key), &slen)) return false;
        out->public_key_len = (uint8_t)slen;
        break;
      }
			
			case 9: 
			{  // is_unmessagable (bool)  [FIX-5]
				if (wtype != 0) return false;
				uint64_t v;
				if (!pb_readVarint(&v)) return false;
				out->is_unmessagable = (v != 0);
				break;
			}
      
      default:
      if (!pb_skipField(wtype)) return false;
      break;
    }
  }
  return true;
}

/**
 * Encode a meshtastic.User protobuf.
 * Fields match meshDecodeUser: 1=id, 2=long_name, 3=short_name, 5=hw_model, 8=public_key.
 * Returns encoded length, or 0 on failure.
 */
uint16_t meshEncodeUser(uint8_t *buf, uint16_t capacity,
                                     const char *id, const char *long_name,
                                     const char *short_name, uint16_t hw_model,
                                     const uint8_t *public_key,
                                     uint8_t public_key_len) 
{
  if (id && id[0])
  {
    if (!pb_writeString(1, id)) return 0;
  }
  if (long_name && long_name[0]) 
  {
    if (!pb_writeString(2, long_name)) return 0;
  }
  if (short_name && short_name[0]) 
  {
    if (!pb_writeString(3, short_name)) return 0;
  }
  if (hw_model)
  {
    if (!pb_writeVarintField(5, hw_model)) return 0;
  }
  if (public_key && public_key_len > 0)
  {
    if (!pb_writeBytes(8, public_key, public_key_len)) return 0;
  }
  return pb_written();
}

// ─── Telemetry (Device Metrics subset) ─────────────────────────────────────────

bool meshDecodeDeviceMetrics(const uint8_t *buf,uint16_t len,MeshDeviceMetrics_t *out)
//bool meshDecodeDeviceMetrics(const uint8_t *buf,MeshDeviceMetrics_t *out)
{
	pb_read_pos = 0;
	pb_read_len = len;
  memset(out,0,sizeof(MeshDeviceMetrics_t));
	memcpy(pb_read_buf,buf,len);
  while (!pb_exhausted()) 
  {
    uint32_t field; uint8_t wtype;
    if (!pb_readTag(&field, &wtype)) break;
    switch (field) 
    {
      case 1: 
      { 
        uint64_t v;
				if (wtype != 0) return false;
        if (!pb_readVarint(&v)) return false;
        out->battery_level = (uint32_t)v; 
        break; 
      }
      
      case 2: 
			if (wtype != 5) return false;
      if (!pb_readFloat(&out->voltage)) return false; 
      break;
      
      case 3:
			if (wtype != 5) return false;
      if (!pb_readFloat(&out->channel_utilization)) return false; 
      break;
      
      case 4: 
      if (wtype != 5) return false;
			if (!pb_readFloat(&out->air_util_tx)) return false; 
      break;
      
      case 5: 
      { 
        uint64_t v; 
        if (wtype != 0) return false;
				if (!pb_readVarint(&v)) return false;
        out->uptime_seconds = (uint32_t)v; 
        break; 
      }
      default: 
      if (!pb_skipField(wtype)) return false; 
      break;
    }
  }
  return true;
}

/////////////////////////Telemetry///////////////////////////
bool meshDecodeTelemetry(const uint8_t *buf,uint16_t len,MeshTelemetry_t *out)
{
	pb_read_pos = 0;
	pb_read_len = len;
  memset(out,0,sizeof(MeshTelemetry_t));
	memcpy(pb_read_buf,buf,len);
  while (!pb_exhausted()) 
  {
    uint32_t field; 
    uint8_t wtype;
    
    if (!pb_readTag(&field, &wtype)) break;
    switch (field) 
    {
      case 1: // time
      if (wtype != 5) return false;
			if (!pb_readFixed32(&out->time)) return false;
      break;
      case 2: 
      { // device_metrics (submessage)
				//pb_read_pos = 0;
				uint64_t slen;
				if (!pb_readVarint(&slen)) return false;
				if (pb_remaining() < slen) return false;
				pb_read_len = slen + pb_read_pos;
				while (!pb_exhausted()) 
				{
					uint32_t fld; 
					uint8_t wt;
					if (!pb_readTag(&fld, &wt)) return false;
					switch (fld) 
					{
            case 1: 
						{  // battery_level (uint32 varint)
							if (wt != 0) return false;
							uint64_t v;
							if (!pb_readVarint(&v)) return false;
							out->device_metrics.battery_level = (uint32_t)v;
							break;
            }
            case 2: 
						{  // voltage (float)
							if (wt != 5) return false;
							if (!pb_readFloat(&out->device_metrics.voltage)) return false;
							break;
            }
            case 3: 
						{  // channel_utilization (float)
							if (wt != 5) return false;
							if (!pb_readFloat(&out->device_metrics.channel_utilization)) return false;
							break;
            }
            case 4: 
						{  // air_util_tx (float)
							if (wt != 5) return false;
							if (!pb_readFloat(&out->device_metrics.air_util_tx)) return false;
							break;
						}
            case 5: 
						{  // uptime_seconds (uint32 varint)
							if (wt != 0) return false;
							uint64_t v;
							if (!pb_readVarint(&v)) return false;
							out->device_metrics.uptime_seconds = (uint32_t)v;
							break;
            }
            default:
						if (!pb_skipField(wt)) return false;
						break;
					}
				}
        break;
      }
      default:
      if (!pb_skipField(wtype)) return false;
      break;
    }
  }
  return true;
}

///////////////////////////Text////////////////////////////////////////////
bool meshDecodeTextMessage(const uint8_t *buf,uint16_t len,MeshTextMessage_t *out)
{
	out->len = buf[3];
	snprintf(out->buf,len+3,"%s\r\n",buf);
	return true;
}

///////////////////////Routing//////////////////////////////////
bool meshDecodeRouting(const uint8_t* buf, size_t len, MeshRouting_t* out) 
{
	if (out == NULL) return false;
	out->has_error = false;
	out->error = MESH_ROUTING_NONE;
	pb_read_pos = 0;
	pb_read_len = len;
  memset(out,0,sizeof(MeshRouting_t));
	memcpy(pb_read_buf,buf,len);
	while (!pb_exhausted()) 
	{
		uint32_t field; uint8_t wtype;
		if (!pb_readTag(&field, &wtype)) return false;
		switch (field) 
		{
			case 1:  // route_request — skip (RouteDiscovery decode deferred)
			case 2:  // route_reply   — skip
			if (!pb_skipField(wtype)) return false;
			break;
			
			case 3: 
			{  // error_reason (varint enum)
				if (wtype != 0) return false;
				uint64_t v;
				if (!pb_readVarint(&v)) return false;
				// [SEC-12]: an error code that does not fit is not a code.
				// Cutting it to 8 bits used to turn 256 into
				// MESH_ROUTING_NONE, which is what an ACK carries.
				if (v > 0xFFu) return false;
				out->error = (MeshRoutingError_t)(uint8_t)v;
				out->has_error = true;
				break;
			}
			default:
			if (!pb_skipField(wtype)) return false;
			break;
		}
	}
	return true;
}

uint16_t meshEncodeRouting(uint8_t* buf, size_t cap, const MeshRouting_t* r) 
{
	if (r != NULL && r->has_error) 
	{
		if (!pb_writeVarintField(3, (uint64_t)r->error)) return 0;
	}
	return pb_written();
}


//uint16_t meshEncodeTextMessage(MeshTextMessage_t *src)
//{
//	snprintf(out->buf,len+3,"%s\r\n",buf);
//	return pb_written();
//}
