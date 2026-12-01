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

# Standard MTB search
MTB_RECIPE_DIR?=$(search)

# CY_TOOLS_DIR fallback for environments where only CY_TOOLS_PATHS is set
CY_TOOLS_DIR?=$(firstword $(CY_TOOLS_PATHS))

include $(CY_TOOLS_DIR)/make/application.mk
