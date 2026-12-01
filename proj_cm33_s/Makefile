################################################################################
# \file Makefile
# \brief Makefile for configuring the Cortex-M33 secure project
################################################################################
# SPDX-License-Identifier: Apache-2.0
################################################################################

include ../common.mk

################################################################################
# Basic Configuration
################################################################################

APPNAME=proj_cm33_s
VERBOSE=

################################################################################
# Advanced Configuration
################################################################################

COMPONENTS+=SECURE_DEVICE
DISABLE_COMPONENTS+=

CORE=CM33
CORE_NAME=CM33_0
VCORE_ATTRS=SECURE
APPTYPE=flash

SOURCES=
INCLUDES=
VFP_SELECT+=
CFLAGS+=
CXXFLAGS+=
ASFLAGS+=
LDFLAGS+=
ifeq ($(TOOLCHAIN),ARM)
 LDFLAGS+=--diag_suppress=L6848
endif
LDLIBS+=
LINKER_SCRIPT=
PREBUILD=
POSTBUILD=

################################################################################
# Paths
################################################################################

CY_APP_PATH=
CY_GETLIBS_SHARED_PATH=../..
CY_GETLIBS_SHARED_NAME=mtb_shared

include $(CY_TOOLS_DIR)/make/start.mk
