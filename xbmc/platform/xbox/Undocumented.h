/*
 *  Copyright (C) 2023-2026 Team Xodi
 *  This file is part of Xodi - https://xodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

// XBE header information
typedef struct _XBE_HEADER
{
  // 000 "XBEH"
  CHAR Magic[4];
  // 004 RSA digital signature of the entire header area
  UCHAR HeaderSignature[256];
  // 104 Base address of XBE image (must be 0x00010000?)
  PVOID BaseAddress;
  // 108 Size of all headers combined - other headers must be within this
  ULONG HeaderSize;
  // 10C Size of entire image
  ULONG ImageSize;
  // 110 Size of this header (always 0x178?)
  ULONG XbeHeaderSize;
  // 114 Image timestamp - unknown format
  ULONG Timestamp;
  // 118 Pointer to certificate data (must be within HeaderSize)
  struct _XBE_CERTIFICATE *Certificate;
  // 11C Number of sections
  DWORD NumSections;
  // 120 Pointer to section headers (must be within HeaderSize)
  struct _XBE_SECTION *Sections;
  // 124 Initialization flags
  ULONG InitFlags;
  // 128 Entry point (XOR'd; see xboxhacker.net)
  PVOID EntryPoint;
  // 12C Pointer to TLS directory
  struct _XBE_TLS_DIRECTORY *TlsDirectory;
  // 130 Stack commit size
  ULONG StackCommit;
  // 134 Heap reserve size
  ULONG HeapReserve;
  // 138 Heap commit size
  ULONG HeapCommit;
  // 13C PE base address (?)
  PVOID PeBaseAddress;
  // 140 PE image size (?)
  ULONG PeImageSize;
  // 144 PE checksum (?)
  ULONG PeChecksum;
  // 148 PE timestamp (?)
  ULONG PeTimestamp;
  // 14C PC path and filename to EXE file from which XBE is derived
  PCSZ PcExePath;
  // 150 PC filename (last part of PcExePath) from which XBE is derived
  PCSZ PcExeFilename;
  // 154 PC filename (Unicode version of PcExeFilename)
  PWSTR PcExeFilenameUnicode;
  // 158 Pointer to kernel thunk table (XOR'd; EFB1F152 debug)
  ULONG_PTR *KernelThunkTable;
  // 15C Non-kernel import table (debug only)
  PVOID DebugImportTable;
  // 160 Number of library headers
  ULONG NumLibraries;
  // 164 Pointer to library headers
  struct _XBE_LIBRARY *Libraries;
  // 168 Pointer to kernel library header
  struct _XBE_LIBRARY *KernelLibrary;
  // 16C Pointer to XAPI library
  struct _XBE_LIBRARY *XapiLibrary;
  // 170 Pointer to logo bitmap (NULL = use default of Microsoft)
  PVOID LogoBitmap;
  // 174 Size of logo bitmap
  ULONG LogoBitmapSize;
  // 178
}
XBE_HEADER, *PXBE_HEADER;

// Certificate structure
typedef struct _XBE_CERTIFICATE
{
  // 000 Size of certificate
  ULONG Size;
  // 004 Certificate timestamp (unknown format)
  ULONG Timestamp;
  // 008 Title ID
  ULONG TitleId;
  // 00C Name of the game (Unicode)
  WCHAR TitleName[40];
  // 05C Alternate title ID's (0-terminated)
  ULONG AlternateTitleIds[16];
  // 09C Allowed media types - 1 bit match between XBE and media = boots
  ULONG MediaTypes;
  // 0A0 Allowed game regions - 1 bit match between this and XBOX = boots
  ULONG GameRegion;
  // 0A4 Allowed game ratings - 1 bit match between this and XBOX = boots
  ULONG GameRating;
  // 0A8 Disk number (?)
  ULONG DiskNumber;
  // 0AC Version (?)
  ULONG Version;
  // 0B0 LAN key for this game
  UCHAR LanKey[16];
  // 0C0 Signature key for this game
  UCHAR SignatureKey[16];
  // 0D0 Signature keys for the alternate title ID's
  UCHAR AlternateSignatureKeys[16][16];
  // 1D0
}
XBE_CERTIFICATE, *PXBE_CERTIFICATE;

extern "C"
{
  extern INT WINAPI XWriteTitleInfoAndRebootA(LPVOID,LPVOID,DWORD,DWORD,LPVOID);
}