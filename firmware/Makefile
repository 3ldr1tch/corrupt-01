# CORRUPT_01
# Embedded firmware build configuration
# REV_00

TARGET = CORRUPT_01

# Application sources
CPP_SOURCES = src/main.cpp

# Portable DSP implementation
CPP_SOURCES += ../dsp/src/SignalProcessor.cpp
CPP_SOURCES += ../dsp/src/engines/CrushEngine.cpp

# Portable DSP headers
C_INCLUDES += -I../dsp/include

# SDK dependency locations
LIBDAISY_DIR = ../lib/libDaisy
DAISYSP_DIR = ../lib/DaisySP

# Compiler optimization
OPT = -O2

# Official Daisy build infrastructure
SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
include $(SYSTEM_FILES_DIR)/Makefile
