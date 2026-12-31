#pragma once


typedef uint16_t charcode_t;

// Control codes for how to pad numeric strings.
enum PaddingMode {
    PADDING_MODE_NONE = 0, // Do not pad the string. Effectively left-justification.
    PADDING_MODE_SPACES, // Right-justify the string, padding with spaces.
    PADDING_MODE_ZEROES, // Right-justify the string, padding with zeroes.
};


/**
 * Managed string buffer.
 */
typedef struct String {
    /// Maximum allocated size of the buffer.
    uint16_t maxSize;

    /// Size of the buffer, at present; the length of the underlying string.
    uint16_t size;

    /// Integrity value specified at allocation time.
    uint32_t integrity;

    /// The underlying character buffer.
    ///
    /// UB: This is meant to be a flexible array, but is purposely defined
    /// incorrectly in order to match the original byte-code. The correct
    /// definition method would be as `data[]`.
    charcode_t data[1];
} String;

/**
 * @brief Init routine. Allocates memory for a new String, initializes it
 * with an integrity-check value, and exposes its address.
 *
 * @param size The size of the new String to allocate from the heap.
 * @return Address to the new String.
 */
String *String_Init(uint32_t size);

/**
 * @brief Free routine. Destroys an existing String and returns its memory
 * to the owning heap.
 *
 * @param string Address to the String to be freed.
 */
void String_Free(String *string);

/**
 * @brief Clears out a string of any existing character data. The first value
 * in the underlying data buffer is set to `CHAR_EOS`, and `string->size` is
 * set to 0.
 *
 * @param string Address to the String to be cleared.
 */
void String_Clear(String *string);

/**
 * @brief Format a number into a destination buffer.
 *
 * The destination buffer must already be initialized.
 *
 * @param[out] dst Destination buffer.
 * @param num Number to be formatted.
 * @param maxDigits Maximum number of digits to format, right-justified.
 * @param paddingMode Padding mode to use when formatting the number.
 */
void String_FormatInt(String *dst, int num, uint32_t maxDigits, enum PaddingMode paddingMode);

/**
 * @brief Counts the number of lines in a string.
 *
 * @param string
 * @return The number of lines in `string`.
 */
uint32_t String_NumLines(const String *string);

/**
 * @brief Copies a specific number of values from a raw character buffer into
 * a managed String.
 *
 * @param[out] dst Destination buffer.
 * @param src Raw character source buffer.
 * @param num Number of values to copy.
 */
void String_CopyNumChars(String *dst, const charcode_t *src, uint32_t num);

/**
 * @brief Accessor for the underlying data buffer of a managed string.
 *
 * @param string
 * @return Underlying data buffer for `string`.
 */
const charcode_t *String_GetData(const String *string);
