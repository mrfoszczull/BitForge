#include "bitforge/format_detect.h"
#include "bitforge/status.h"

#define PE_DOS_SIGNATURE_0 0x4D
#define PE_DOS_SIGNATURE_1 0x5A

#define PE_SIGNATURE_0 0x50
#define PE_SIGNATURE_1 0x45
#define PE_SIGNATURE_2 0x00
#define PE_SIGNATURE_3 0x00

#define PE_OFFSET_FIELD 0x3C
#define PE_DOS_HEADER_MIN_SIZE 0x40

static const uint8_t ELF_SIGNATURE[] = {0x7F, 0x45, 0x4C, 0x46};

static const uint8_t PNG_SIGNATURE[] = {
    0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};

static const uint8_t BMP_SIGNATURE[] = {0x42, 0x4D};

static const uint8_t WAV_RIFF_SIGNATURE[] = {0x52, 0x49, 0x46, 0x46};

static const uint8_t WAV_WAVE_SIGNATURE[] = {0x57, 0x41, 0x56, 0x45};

static int bf_match_signature(const uint8_t *data, size_t size,
    const uint8_t *signature, size_t signature_size)
{
	if (data == NULL || signature == NULL)
		return 0;

	if (size < signature_size)
		return 0;

	for (size_t i = 0; i < signature_size; ++i) {
		if (data[i] != signature[i])
			return 0;
	}

	return 1;
}

static int bf_detect_pe(const uint8_t *data, size_t size)
{
	if (size < PE_DOS_HEADER_MIN_SIZE)
		return 0;

	if (data[0] != PE_DOS_SIGNATURE_0 || data[1] != PE_DOS_SIGNATURE_1) {
		return 0;
	}

	uint32_t pe_offset = (uint32_t)data[PE_OFFSET_FIELD] |
			     ((uint32_t)data[PE_OFFSET_FIELD + 1] << 8) |
			     ((uint32_t)data[PE_OFFSET_FIELD + 2] << 16) |
			     ((uint32_t)data[PE_OFFSET_FIELD + 3] << 24);

	if ((uint64_t)pe_offset > (uint64_t)size)
		return 0;

	if (size - (size_t)pe_offset < 4)
		return 0;

	return data[pe_offset] == PE_SIGNATURE_0 &&
	       data[pe_offset + 1] == PE_SIGNATURE_1 &&
	       data[pe_offset + 2] == PE_SIGNATURE_2 &&
	       data[pe_offset + 3] == PE_SIGNATURE_3;
}

bf_status bf_detect_format(
    const uint8_t *data, size_t size, bf_format_t *out_format)
{
	if (out_format == NULL)
		return BF_EINVAL;

	*out_format = BF_FORMAT_UNKNOWN;

	if (data == NULL)
		return BF_EINVAL;

	if (size == 0)
		return BF_OK;

	/* PE */
	if (bf_detect_pe(data, size)) {
		*out_format = BF_FORMAT_PE;
		return BF_OK;
	}

	/* ELF */
	if (bf_match_signature(
		data, size, ELF_SIGNATURE, sizeof(ELF_SIGNATURE))) {
		*out_format = BF_FORMAT_ELF;
		return BF_OK;
	}

	/* PNG */
	if (bf_match_signature(
		data, size, PNG_SIGNATURE, sizeof(PNG_SIGNATURE))) {
		*out_format = BF_FORMAT_PNG;
		return BF_OK;
	}

	/* BMP */
	if (bf_match_signature(
		data, size, BMP_SIGNATURE, sizeof(BMP_SIGNATURE))) {
		*out_format = BF_FORMAT_BMP;
		return BF_OK;
	}

	/* WAV */
	if (size >= 12 &&
	    bf_match_signature(
		data, size, WAV_RIFF_SIGNATURE, sizeof(WAV_RIFF_SIGNATURE)) &&
	    bf_match_signature(data + 8, size - 8, WAV_WAVE_SIGNATURE,
		sizeof(WAV_WAVE_SIGNATURE))) {
		*out_format = BF_FORMAT_WAV;
		return BF_OK;
	}

	return BF_OK;
}
