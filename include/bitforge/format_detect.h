#ifndef BITFORGE_FORMAT_DETECT_H
#define BITFORGE_FORMAT_DETECT_H

#include <stdint.h>
#include <stddef.h>

#include "status.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Supported file formats.
 *
 * Describes the file format detected by bf_detect_format().
 */
typedef enum bf_format {
	/** Unknown or unsupported file format. */
	BF_FORMAT_UNKNOWN = 0,

	/** Microsoft Portable Executable format (.exe, .dll, .sys). */
	BF_FORMAT_PE,

	/** Executable and Linkable Format (ELF). */
	BF_FORMAT_ELF,

	/** Portable Network Graphics image format (.png). */
	BF_FORMAT_PNG,

	/** Bitmap image format (.bmp). */
	BF_FORMAT_BMP,

	/** Waveform Audio File Format (.wav). */
	BF_FORMAT_WAV

} bf_format_t;

/**
 * @brief Detects the file format of a byte buffer.
 *
 * Identifies the format by examining the buffer's binary signature
 * and, when necessary, selected header fields.
 *
 * The function does not perform full file validation or parsing.
 *
 * @param[in] data Pointer to the buffer containing file data.
 * @param[in] size Size of the buffer in bytes.
 * @param[out] out_format Pointer to a variable receiving the detected
 *                        format. Receives BF_FORMAT_UNKNOWN if the
 *                        format cannot be identified.
 *
 * @return BF_OK if detection completes successfully, even if the format
 *         is unknown.
 * @return BF_INVALID_ARGUMENT if data or out_format is NULL.
 */
bf_status bf_detect_format(
    const uint8_t *data, size_t size, bf_format_t *out_format);

#ifdef __cplusplus
}
#endif

#endif /* BITFORGE_FORMAT_DETECT_H */
