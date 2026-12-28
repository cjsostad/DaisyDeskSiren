# Production build for the Seed3 Desktop DevKit. Run make from the repository root.
TARGET = DubSauce

DEBUG = 0
OPT = -O3

APP_TYPE = BOOT_SRAM

CPP_SOURCES = src/main_dubsauce.cpp

C_INCLUDES += -Isrc

LIBDAISY_DIR = libDaisy
DAISYSP_DIR  = DaisySP

USE_FATFS = 0

SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core

BOOT_BIN = $(SYSTEM_FILES_DIR)/dsy_bootloader_v6_4-extdfu-2000ms.bin

include $(SYSTEM_FILES_DIR)/Makefile
