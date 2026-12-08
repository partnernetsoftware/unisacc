# Third-Party Notices

unisacc is licensed under MIT OR Apache-2.0 (see LICENSE-MIT and LICENSE-APACHE).
The files listed below contain or derive from third-party work and remain under
their original terms.

The directory `ujs/` belongs to a separate research lane; its license status is
being settled with its maintainer (`ujs/package.json` currently says
"UNLICENSED") and it is excluded from the grant above until that is resolved.

## puff (zlib license)

- Files: `cx/runtime/codec.cx`, `exec/c/codec.h`,
  `exec/tape/guests/codec_inflate_guest.cx` (the notice is being added to this
  last file in the next maintenance release)
- Origin: puff 2.3 by Mark Adler, part of the zlib distribution (contrib/puff)
- Copyright (C) 2002-2013 Mark Adler, all rights reserved
- Status: altered (bounded error returns, 9-bit prefix lookup, overlapping
  pointer copy, exact extents, slice-by-4 CRC32). These are not the original
  software.

  This software is provided 'as-is', without any express or implied warranty.
  In no event will the author be held liable for any damages arising from the
  use of this software. Permission is granted to anyone to use this software
  for any purpose, including commercial applications, and to alter it and
  redistribute it freely, subject to the following restrictions:
  1. The origin of this software must not be misrepresented; you must not claim
     that you wrote the original software. If you use this software in a
     product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.

`ext/textx/inflate.cx` is an independent DEFLATE decoder written in the style of
puff; it is acknowledged here as prior art.

## fdlibm (Sun Microsystems)

- File: `include/math.h` (exp, log, log10, sin, cos, tan, atan, atan2, asin,
  acos, expm1, sinh, cosh, tanh, pow, nextafter); the verbatim notice is being
  restored in the file header in the next maintenance release
- Origin: FreeBSD/Sun fdlibm, adapted to the unisa C subset

  Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
  Developed at SunPro, a Sun Microsystems, Inc. business.
  Permission to use, copy, modify, and distribute this software is freely
  granted, provided that this notice is preserved.

## Droid Sans Fallback glyph subset (Apache-2.0)

- Files: `docs/uxe/water-keeps/d2-type.rgba`, with the full license text in
  `docs/uxe/water-keeps/font-license.txt` and
  `ujs/practice/uxe/products/d2/font-license.txt`
- Copyright 2006, 2007, 2008, 2009, 2010 Google Corp.
- Status: modified (19 glyphs selected, rasters thresholded)

## three.js (MIT)

- File: `ujs/practice/web/game/three.module.js`
- Copyright 2010-2023 Three.js Authors, SPDX-License-Identifier: MIT
- Status: vendored unmodified

## NVIDIA FXAA (BSD-3-Clause)

- Files: `ujs/practice/uxe/base/gpu-native-fxaa.frag`,
  `ujs/practice/uxe/base/postprocess-rgba8.ujs`
- Copyright (c) 2014-2015, NVIDIA CORPORATION. All rights reserved.
- Status: edge rule adapted from the shader bundled with three.js r160; the full
  BSD-3-Clause text is kept in each file

## miniz (MIT)

- Files: `archive/testing-c43-legacy/tests/fb12/*/miniz*.c`, `miniz*.h`
- Copyright 2013-2014 RAD Game Tools and Valve Software
- Copyright 2010-2014 Rich Geldreich and Tenacious Software LLC
- Status: vendored as compiler test input only; not part of any product

## Materials referenced but not redistributed

- c-testsuite (`tests/corpus-ctestsuite/upstream.tsv`): sources and expected
  outputs are fetched by pinned revision and SHA-256. Only metadata and minimal
  reproducers are kept here.
- libffi and SQLite are loaded from the host at run time; no source or binary
  is included.
- `ujs/practice/cloudflare/uxe-live/package-lock.json` names npm dependencies
  under their own licenses (including LGPL-3.0-or-later libvips builds used by
  sharp). None of that code is included in this repository.

## Interface facts

Header layouts, system call numbers and constants in `include/` describe the
Linux, XNU and Windows kernel and loader interfaces. The C library in `include/`
is an original implementation and contains no musl or glibc source.
