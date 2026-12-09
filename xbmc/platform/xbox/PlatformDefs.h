/*
 *  Copyright (C) 2023-2026 Team Xodi
 *  This file is part of Xodi - https://xodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <windows.h>
#include <winsockx.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include <time.h>
#include <inttypes.h>

#define LINE_ENDING "\r\n"

#define __stat64 stat

struct _stati64 {
  dev_t st_dev;
  ino_t st_ino;
  unsigned short st_mode;
  short          st_nlink;
  short          st_uid;
  short          st_gid;
  dev_t st_rdev;
  long long  st_size;
  time_t _st_atime;
  time_t _st_mtime;
  time_t _st_ctime;
};

// Missing in RXDK
#define PRIuS "Iu"
#define PRIdS "Id"

/* DLL Loader */
DECLARE_HANDLE(HRSRC);
DECLARE_HANDLE(HWINEVENTHOOK);
DECLARE_HANDLE(HBRUSH);
DECLARE_HANDLE(HMONITOR);
DECLARE_HANDLE(HDC);
DECLARE_HANDLE(HPALETTE);
DECLARE_HANDLE(HBITMAP);
DECLARE_HANDLE(HICON);

typedef HANDLE HGDIOBJ;
typedef HICON HCURSOR;
typedef int (__cdecl *_onexit_t)(void);
// end

extern "C" char * strptime(const char *buf, const char *fmt, struct tm *tm);
