#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include "bitforge/format_detect.h"

static int failures = 0;

#define CHECK(cond)                                                            \
	do {                                                                   \
		if (!(cond)) {                                                 \
			fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, \
			    __LINE__, #cond);                                  \
			failures++;                                            \
		}                                                              \
	} while (0)

static void test_elf_detection(void)
{
	const uint8_t data[] = {0x7F, 0x45, 0x4C, 0x46};

	bf_format_t format = BF_FORMAT_UNKNOWN;

	bf_status status = bf_detect_format(data, sizeof(data), &format);

	CHECK(status == BF_OK);
	CHECK(format == BF_FORMAT_ELF);
}

static void test_png_detection(void)
{
	const uint8_t data[] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};

	bf_format_t format = BF_FORMAT_UNKNOWN;

	bf_status status = bf_detect_format(data, sizeof(data), &format);

	CHECK(status == BF_OK);
	CHECK(format == BF_FORMAT_PNG);
}

static void test_bmp_detection(void)
{
	const uint8_t data[] = {0x42, 0x4D};

	bf_format_t format = BF_FORMAT_UNKNOWN;

	bf_status status = bf_detect_format(data, sizeof(data), &format);

	CHECK(status == BF_OK);
	CHECK(format == BF_FORMAT_BMP);
}

static void test_wav_detection(void)
{
	const uint8_t data[] = {0x52, 0x49, 0x46, 0x46, 0x24, 0x00, 0x00, 0x00,
	    0x57, 0x41, 0x56, 0x45};

	bf_format_t format = BF_FORMAT_UNKNOWN;

	bf_status status = bf_detect_format(data, sizeof(data), &format);

	CHECK(status == BF_OK);
	CHECK(format == BF_FORMAT_WAV);
}

static void test_pe_detection(void)
{
	uint8_t data[128] = {0};

	data[0] = 0x4D;
	data[1] = 0x5A;

	/* PE header offset = 0x40 */
	data[0x3C] = 0x40;

	/* PE signature */
	data[0x40] = 0x50;
	data[0x41] = 0x45;
	data[0x42] = 0x00;
	data[0x43] = 0x00;

	bf_format_t format = BF_FORMAT_UNKNOWN;

	bf_status status = bf_detect_format(data, sizeof(data), &format);

	CHECK(status == BF_OK);
	CHECK(format == BF_FORMAT_PE);
}

static void test_unknown_format(void)
{
	const uint8_t data[] = {0x01, 0x02, 0x03, 0x04};

	bf_format_t format = BF_FORMAT_PE;

	bf_status status = bf_detect_format(data, sizeof(data), &format);

	CHECK(status == BF_OK);
	CHECK(format == BF_FORMAT_UNKNOWN);
}

static void test_empty_buffer(void)
{
	const uint8_t data[] = {0};

	bf_format_t format = BF_FORMAT_PE;

	bf_status status = bf_detect_format(data, 0, &format);

	CHECK(status == BF_OK);
	CHECK(format == BF_FORMAT_UNKNOWN);
}

static void test_invalid_pe_offset(void)
{
	uint8_t data[128] = {0};

	data[0] = 0x4D;
	data[1] = 0x5A;

	/* PE offset points outside the buffer. */
	data[0x3C] = 0xFF;
	data[0x3D] = 0xFF;
	data[0x3E] = 0xFF;
	data[0x3F] = 0xFF;

	bf_format_t format = BF_FORMAT_UNKNOWN;

	bf_status status = bf_detect_format(data, sizeof(data), &format);

	CHECK(status == BF_OK);
	CHECK(format == BF_FORMAT_UNKNOWN);
}

static void test_null_data(void)
{
	bf_format_t format = BF_FORMAT_PE;

	bf_status status = bf_detect_format(NULL, 10, &format);

	CHECK(status == BF_EINVAL);
	CHECK(format == BF_FORMAT_UNKNOWN);
}

static void test_null_output(void)
{
	const uint8_t data[] = {0x7F, 0x45, 0x4C, 0x46};

	bf_status status = bf_detect_format(data, sizeof(data), NULL);

	CHECK(status == BF_EINVAL);
}

static void test_short_pe_buffer(void)
{
	const uint8_t data[] = {0x4D, 0x5A};

	bf_format_t format = BF_FORMAT_PE;

	bf_status status = bf_detect_format(data, sizeof(data), &format);

	CHECK(status == BF_OK);
	CHECK(format == BF_FORMAT_UNKNOWN);
}

int main(void)
{
	test_elf_detection();
	test_png_detection();
	test_bmp_detection();
	test_wav_detection();
	test_pe_detection();
	test_unknown_format();
	test_empty_buffer();
	test_invalid_pe_offset();
	test_null_data();
	test_null_output();
	test_short_pe_buffer();

	if (failures != 0) {
		fprintf(stderr, "\nFormat detection tests: %d failure(s)\n",
		    failures);
		return 1;
	}

	printf("Format detection tests: all passed\n");
	return 0;
}
