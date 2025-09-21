#include <stddef.h>
#include <stdint.h>

#include "uefi.h"

efi_status_t efi_main(efi_handle_t handle, struct efi_system_table *system_table) {
	system_table->conout->output_string(system_table->conout, u"FrozenOS cryo UEFI Bootloader\r\n");

	return EFI_SUCCESS;
}
