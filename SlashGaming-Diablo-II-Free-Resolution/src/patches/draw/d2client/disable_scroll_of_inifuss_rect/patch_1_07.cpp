/**
 * SlashGaming Diablo II Free Resolution
 * Copyright (C) 2019-2024  Mir Drualga
 *
 * This file is part of SlashGaming Diablo II Free Resolution.
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU Affero General Public License as published
 *  by the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU Affero General Public License for more details.
 *
 *  You should have received a copy of the GNU Affero General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 *  Additional permissions under GNU Affero General Public License version 3
 *  section 7
 *
 *  If you modify this Program, or any covered work, by linking or combining
 *  it with Diablo II (or a modified version of that game and its
 *  libraries), containing parts covered by the terms of Blizzard End User
 *  License Agreement, the licensors of this Program grant you additional
 *  permission to convey the resulting work. This additional permission is
 *  also extended to any combination of expansions, mods, and remasters of
 *  the game.
 *
 *  If you modify this Program, or any covered work, by linking or combining
 *  it with any Graphics Device Interface (GDI), DirectDraw, Direct3D,
 *  Glide, OpenGL, or Rave wrapper (or modified versions of those
 *  libraries), containing parts not covered by a compatible license, the
 *  licensors of this Program grant you additional permission to convey the
 *  resulting work.
 *
 *  If you modify this Program, or any covered work, by linking or combining
 *  it with any library (or a modified version of that library) that links
 *  to Diablo II (or a modified version of that game and its libraries),
 *  containing parts not covered by a compatible license, the licensors of
 *  this Program grant you additional permission to convey the resulting
 *  work.
 */

#include "patch_1_07.hpp"

#include <stddef.h>
#include <mdc/wchar_t/filew.h>
#include "../../../../helper/unsupported_game_version.hpp"

namespace sgd2fr {
namespace d2client {

DisableScrollOfInifussRectPatch_1_07::DisableScrollOfInifussRectPatch_1_07()
    : AbstractVersionPatch(this->patches_, kPatchesCount) {
  // Disable the black rectangle in the Scoll of Inifuss screen.
  PatchAddressAndSize patch_address_and_size_01 =
      GetPatchAddressAndSize01();
  ::mapi::GamePatch patch_01 = ::mapi::GamePatch::MakeGameNopPatch(
      patch_address_and_size_01.first,
      patch_address_and_size_01.second);

  this->patches_[0].Swap(patch_01);
}

PatchAddressAndSize
DisableScrollOfInifussRectPatch_1_07::GetPatchAddressAndSize01() {
  /*
   * How to find patch locations:
   * 1. Search for the locations where the 7-bit null-terminated ASCII
   *    text "%s\UI\MENU\scroin" is used. This text should be in a Read
   *    Only section.
   * 2. Scroll up to find a call to D2GFX.DrawRectangle. Patch out that
   *    function call.
   */

  ::d2::GameVersion running_game_version = ::d2::game_version::GetRunning();

  switch (running_game_version) {

    case ::d2::GameVersion::k1_09D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client, 0x8330C),
              0x83339 - 0x8330C);
    }

    case ::d2::GameVersion::k1_13C: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client, 0x7C38D),
              0x7C3BA - 0x7C38D);
    }

    case ::d2::GameVersion::k1_13D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client, 0x7516D),
              0x7519A - 0x7516D);
    }

    case ::d2::GameVersion::kLod1_14D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client, 0x9FA20),
              0x9FA4D - 0x9FA20);
    }

    default: {
      ExitOnUnsupportedGameVersion(__FILEW__, __LINE__);
    }
  }
}

} // namespace d2client
} // namespace sgd2fr
