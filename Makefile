################################################################################
# \file Makefile
# \brief PSE84_all - enable all peripherals on KIT_PSE84_AI
################################################################################

MTB_TYPE=APPLICATION

TARGET=APP_KIT_PSE84_AI

APPNAME=PSE84_all

TOOLCHAIN=GCC_ARM

CONFIG=Debug

# Core project for this application
CORE?=CM33
APP_CORE?=CM33_NS

# Use local BSP
MBSPSEARCH=$(CURDIR)/bsps

SOURCES=\
  proj_cm33_ns/main.c

INCLUDES=\
  proj_cm33_ns

# Enable all peripheral-related components available in BSP
COMPONENTS=

DEFINES=

# Pull in core-make
ifeq ($(OS),Windows_NT)
$(error Windows not supported in this environment)
endif

# Standard MTB search
MTB_RECIPE_DIR?=$(search)

include $(CY_TOOLS_DIR)/make/application.mk
