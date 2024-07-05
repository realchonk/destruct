#define DST_LITTLE_ENDIAN 1234
#define DST_BIG_ENDIAN 4321

static uint8_t dst_read8 (const uint8_t *ptr)
{
	return *ptr;
}

static uint16_t dst_read16 (const uint8_t *ptr)
{
	const uint16_t b0 = ptr[0];
	const uint16_t b1 = ptr[1];

#ifdef DST_FROM_ENDIAN == DST_LITTLE_ENDIAN
	return b0 | (b1 << 8);
#elif DST_FROM_ENDIAN == DST_BIG_ENDIAN
	return b1 | (b0 << 8);
#endif
}

static uint32_t dst_read32 (const uint8_t *ptr)
{
	const uint32_t b0 = ptr[0];
	const uint32_t b1 = ptr[1];
	const uint32_t b2 = ptr[2];
	const uint32_t b3 = ptr[3];

#ifdef DST_FROM_ENDIAN == DST_LITTLE_ENDIAN
	return b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);
#elif DST_FROM_ENDIAN == DST_BIG_ENDIAN
	return b3 | (b2 << 8) | (b1 << 16) | (b0 << 24);
#endif
}

static uint64_t dst_read64 (const uint8_t *ptr)
{
	const uint64_t b0 = ptr[0];
	const uint64_t b1 = ptr[1];
	const uint64_t b2 = ptr[2];
	const uint64_t b3 = ptr[3];
	const uint64_t b4 = ptr[4];
	const uint64_t b5 = ptr[5];
	const uint64_t b6 = ptr[6];
	const uint64_t b7 = ptr[7];

#ifdef DST_FROM_ENDIAN == DST_LITTLE_ENDIAN
	return b0 | (b1 << 8) | (b2 << 16) | (b3 << 24) | (b4 << 32) | (b5 << 40) | (b6 << 48) | (b7 << 56);
#elif DST_FROM_ENDIAN == DST_BIG_ENDIAN
	return b7 | (b6 << 8) | (b5 << 16) | (b4 << 24) | (b3 << 32) | (b2 << 40) | (b1 << 48) | (b0 << 56);
#endif
}

static void dst_write8 (uint8_t *ptr, uint8_t x)
{
	*ptr = x;
}

static void dst_write16 (uint8_t *ptr, uint16_t x)
{
	const uint8_t b0 = x & 0xff;
	const uint8_t b1 = x >> 8;

#ifdef DST_TO_ENDIAN == DST_LITTLE_ENDIAN
	ptr[0] = b0;
	ptr[1] = b1;
#else
	ptr[0] = b1;
	ptr[1] = b0;
#endif
}

static void dst_write32 (uint8_t *ptr, uint32_t x)
{
	const uint8_t b0 = x & 0xff;
	const uint8_t b1 = (x >> 8) & 0xff;
	const uint8_t b2 = (x >> 16) & 0xff;
	const uint8_t b3 = (x >> 24) & 0xff;

#ifdef DST_TO_ENDIAN == DST_LITTLE_ENDIAN
	ptr[0] = b0;
	ptr[1] = b1;
	ptr[2] = b2;
	ptr[3] = b3;
#else
	ptr[0] = b3;
	ptr[1] = b2;
	ptr[2] = b1;
	ptr[3] = b0;
#endif
}

static void dst_write64 (uint8_t *ptr, uint64_t x)
{
	const uint8_t b0 = x & 0xff;
	const uint8_t b1 = (x >> 8) & 0xff;
	const uint8_t b2 = (x >> 16) & 0xff;
	const uint8_t b3 = (x >> 24) & 0xff;
	const uint8_t b4 = (x >> 32) & 0xff;
	const uint8_t b5 = (x >> 40) & 0xff;
	const uint8_t b6 = (x >> 48) & 0xff;
	const uint8_t b7 = (x >> 56) & 0xff;

#ifdef DST_TO_ENDIAN == DST_LITTLE_ENDIAN
	ptr[0] = b0;
	ptr[1] = b1;
	ptr[2] = b2;
	ptr[3] = b3;
	ptr[4] = b4;
	ptr[5] = b5;
	ptr[6] = b6;
	ptr[7] = b7;
#else
	ptr[0] = b7;
	ptr[1] = b6;
	ptr[2] = b5;
	ptr[3] = b4;
	ptr[4] = b3;
	ptr[5] = b2;
	ptr[6] = b1;
	ptr[7] = b0;
#endif
}
