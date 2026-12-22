BLOCKSDS	?= /opt/blocksds/core
BLOCKSDSEXT	?= /opt/blocksds/external

NAME		:= gta-lcs-nds-dev
GAME_TITLE	:= GTA LCS NDS Dev
GAME_SUBTITLE	:= 3D Development Prototype
GAME_AUTHOR	:= Homebrew

# BlocksDS default ARM9 makefile searches this directory recursively.
SOURCEDIRS	:= source
INCLUDEDIRS	:= include

include $(BLOCKSDS)/sys/default_makefiles/rom_arm9/Makefile
