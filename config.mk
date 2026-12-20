# Enable LTO when making a release build. Disable by setting to 0.
USE_LTO_ON_RELEASE ?= 1

# Separate unused routines and data for the linker's existing garbage collector.
CFLAGS += -ffunction-sections -fdata-sections
