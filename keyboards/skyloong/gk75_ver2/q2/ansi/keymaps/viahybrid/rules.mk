VIA_ENABLE = yes
OPENRGB_ENABLE = yes
VIA_OPENRGB_HYBRID = yes
ENCODER_MAP_ENABLE = yes
RAW_ENABLE = yes
CONSOLE_ENABLE = no
LTO_ENABLE = yes
MUSIC_ENABLE = no


# SOCD Cleaner support for gaming
SRC += features/socd_cleaner.c

# Size reduction options for debug builds (STM32F103C8T6: 64KB - 8KB bootloader = 56KB max)
ifeq ($(CONSOLE_ENABLE),yes)
    # Reduce link-time optimization level for smaller size
    LTO_ENABLE = yes
    # Disable features that consume flash space
    COMMAND_ENABLE = no
    MOUSEKEY_ENABLE = no
    EXTRAKEY_ENABLE = no
    NKRO_ENABLE = no
    # Use smaller printf implementation
    PRINTF_SUPPORT = light
endif
