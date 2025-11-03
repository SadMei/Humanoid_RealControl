// Copyright (c) 2022 ChenJun
// Licensed under the MIT License.

#ifndef RM_SERIAL_DRIVER__PACKET_HPP_
#define RM_SERIAL_DRIVER__PACKET_HPP_

#include <algorithm>
#include <cstdint>
#include <vector>

struct ReceivePacket
{
	uint8_t header = 0x5A;
	float Lfx;
 	float Lfy;
	float Lfz;
	float LMx;
	float LMy;
	float LMz;
	float Rfx;
	float Rfy;
	float Rfz;
	float RMx;
	float RMy;
	float RMz;
	uint16_t checksum = 0;
} __attribute__((packed));

struct SendPacket
{

} __attribute__((packed));

inline ReceivePacket fromVector(const uint8_t* data)
{
	ReceivePacket packet;
	std::copy(data, data + sizeof(ReceivePacket), reinterpret_cast<uint8_t*>(&packet));
	return packet;
}

inline uint8_t* toVector(const SendPacket& data)
{
	uint8_t packet[sizeof(SendPacket)];
	std::copy(
			reinterpret_cast<const uint8_t*>(&data),
			reinterpret_cast<const uint8_t*>(&data) + sizeof(SendPacket), packet);
	return packet;
}

#endif  // RM_SERIAL_DRIVER__PACKET_HPP_