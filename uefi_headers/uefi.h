#ifndef UEFI_H
#define UEFI_H

#include <stdint.h>

// UEFI Data Types - Section 2.3
typedef uint64_t efi_status_t;
typedef void *efi_handle_t;
typedef void *efi_event_t;
typedef uint64_t efi_lba_t;
typedef uint64_t efi_tpl_t;

// UEFI GUID Format - Appendex A
typedef struct {
	uint32_t data_1;
	uint16_t data_2;
	uint16_t data_3;
	uint8_t data_4[8];
} efi_guid_t;

// UEFI Status Code - Appendex D
#define EFI_SUCCESS 0

// EFI Table Header - Section 4.2
struct efi_table_header {
	uint64_t signature;
	uint32_t revision;
	uint32_t header_size;
	uint32_t crc32;
	uint32_t reserved;
};

// EFI System Table - Section 4.3
struct efi_system_table {
	struct efi_table_header header;
	uint16_t *firmware_vendor;
	uint32_t firmware_revision;
	efi_handle_t console_in_handle;
	void *conin;
	efi_handle_t console_out_handle;
	struct efi_simple_text_output_protocol *conout;
	efi_handle_t standard_error_handle;
	struct efi_simple_text_output_protocol *stderr;
	void *runtime_service;
	void *boot_service;
	uint64_t number_of_table_entries;
	void *configuration_table;
};

// EFI Simple Text Output Protocol - Section 12.4
struct efi_simple_text_output_protocol {
	efi_status_t (*reset)(struct efi_simple_text_output_protocol *this, bool extended_verification);
	efi_status_t (*output_string)(struct efi_simple_text_output_protocol *this, uint16_t *string);
	efi_status_t (*test_string)(struct efi_simple_text_output_protocol *this, uint16_t *string);
	efi_status_t (*query_mode)(struct efi_simple_text_output_protocol *this, uint64_t mode_number,
							   uint64_t *columns, uint64_t *rows);
	efi_status_t (*set_mode)(struct efi_simple_text_output_protocol *this, uint64_t mode_number);
	efi_status_t (*set_attribute)(struct efi_simple_text_output_protocol *this, uint64_t attribute);
	efi_status_t (*clear_screen)(struct efi_simple_text_output_protocol *this);
	efi_status_t (*set_cursor_position)(struct efi_simple_text_output_protocol *this,
										uint64_t column, uint64_t row);
	efi_status_t (*enable_cursor)(struct efi_simple_text_output_protocol *this, bool visible);
	void *mode;
};

#endif
