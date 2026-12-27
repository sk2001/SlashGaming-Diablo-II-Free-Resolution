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

#include "patch_1_09d.hpp"
#include "config.hpp"
#include "patches/required/d2client/set_tile_culling_bound/replacement.hpp"

#include <stddef.h>
#include <wchar.h>
#include "helper/unsupported_game_version.hpp"

extern "C" {

void __cdecl
D2Client_DrawScreenBackgroundPatch_1_09D_InterceptionFunc01();

} // extern "C"

namespace sgd2fr {
namespace d2client {

DrawScreenBackgroundPatch_1_09D::DrawScreenBackgroundPatch_1_09D()
    : AbstractVersionPatch(
          this->patches_,
          config::IsTransparentScreenBackground() ? kPatchesCount : kPatchesCount - 5
      ) {
  // Draw the new screen background.
  PatchAddressAndSize patch_address_and_size_01 = GetPatchAddressAndSize01();
  ::mapi::GamePatch patch_01 = ::mapi::GamePatch::MakeGameBranchPatch(
      patch_address_and_size_01.first,
      ::mapi::BranchType::kCall,
      &D2Client_DrawScreenBackgroundPatch_1_09D_InterceptionFunc01,
      patch_address_and_size_01.second
  );
  this->patches_[0].Swap(patch_01);

  // Disable the left screen background.
  PatchAddressAndSize patch_address_and_size_02 = GetPatchAddressAndSize02();
  ::mapi::GamePatch patch_02 = ::mapi::GamePatch::MakeGameNopPatch(
      patch_address_and_size_02.first,
      patch_address_and_size_02.second
  );
  this->patches_[1].Swap(patch_02);

  // Disable the right screen background.
  PatchAddressAndSize patch_address_and_size_03 = GetPatchAddressAndSize03();
  ::mapi::GamePatch patch_03 = ::mapi::GamePatch::MakeGameNopPatch(
      patch_address_and_size_03.first,
      patch_address_and_size_03.second
  );
  this->patches_[2].Swap(patch_03);

  if (config::IsTransparentScreenBackground()) {
    // The game skips parts of the drawing of the world while both sides have
    // a panel open: its tiles, their preparation and the world cells.
    static constexpr struct { int offset; int size; } kBothPanelsTests[] = {
        { 0x56FA3, 2 }, { 0x4CAF0, 2 }, { 0x7617D, 2 }
    };

    for (int i = 0; i < 3; i += 1) {
      ::mapi::GamePatch nop_patch = ::mapi::GamePatch::MakeGameNopPatch(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              kBothPanelsTests[i].offset
          ),
          kBothPanelsTests[i].size
      );
      this->patches_[3 + i].Swap(nop_patch);
    }

    // With one panel open, prepare the world cells under it too.
    ::mapi::GamePatch cells_patch = ::mapi::GamePatch::MakeGameBranchPatch(
        ::mapi::GameAddress::FromOffset(
            ::d2::DefaultLibrary::kD2Client,
            0xDDBC3
        ),
        ::mapi::BranchType::kCall,
        reinterpret_cast<void (*)()>(
            &::sgd2fr::patches::Sgd2fr_D2Client_SetViewCellsRect
        ),
        6
    );
    this->patches_[6].Swap(cells_patch);

    // Without this, the ground stays unlit, so black, under an open panel.
    ::mapi::GamePatch light_patch = ::mapi::GamePatch::MakeGameBranchPatch(
        ::mapi::GameAddress::FromOffset(
            ::d2::DefaultLibrary::kD2Client,
            0xDDC4F
        ),
        ::mapi::BranchType::kCall,
        reinterpret_cast<void (*)()>(
            &::sgd2fr::patches::Sgd2fr_D2Client_SetLightGridOrigin
        ),
        5
    );
    this->patches_[7].Swap(light_patch);
  }
}

PatchAddressAndSize
DrawScreenBackgroundPatch_1_09D::GetPatchAddressAndSize01() {
  /*
  * How to find patch locations:
  * 1. Start a game with any character.
  * 2. Search for the locations where the 7-bit null-terminated ASCII
  *    text "ACT%d" is used.
  * 3. Breakpoint in the function and follow the code to the return.
  * 4. The return address is the patch location.
  */

  ::d2::GameVersion running_game_version = ::d2::game_version::GetRunning();

  switch (running_game_version) {
    case ::d2::GameVersion::k1_09D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x8696B
          ),
          0x86970 - 0x8696B
      );
    }

    case ::d2::GameVersion::k1_13C: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0xC3AA6
          ),
          0xC3AAB - 0xC3AA6
      );
    }

    case ::d2::GameVersion::k1_13D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x1D4A6
          ),
          0x1D4AB - 0x1D4A6
      );
    }

    case ::d2::GameVersion::kLod1_14D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x56FAF
          ),
          0x56FB4 - 0x56FAF
      );
    }

    default: {
      ExitOnUnsupportedGameVersion(__FILEW__, __LINE__);
    }
  }
}

PatchAddressAndSize
DrawScreenBackgroundPatch_1_09D::GetPatchAddressAndSize02() {
  /*
  * How to find patch locations:
  * 1. Search for the locations where the 7-bit null-terminated ASCII
  *    text "Panel\800BorderFrame" is used. There will be two
  *    addresses.
  * 2. Determine which one of the addresses is used for the left
  *    screen.
  */

  ::d2::GameVersion running_game_version = ::d2::game_version::GetRunning();

  switch (running_game_version) {
    case ::d2::GameVersion::k1_09D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x58F1B
          ),
          0x58FB1 - 0x58F1B
      );
    }

    case ::d2::GameVersion::k1_13C: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x271ED
          ),
          0x27287 - 0x271ED
      );
    }

    case ::d2::GameVersion::k1_13D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x6D2DD
          ),
          0x6D377 - 0x6D2DD
      );
    }

    case ::d2::GameVersion::kLod1_14D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x9865E
          ),
          0x986FC - 0x9865E
      );
    }

    default: {
      ExitOnUnsupportedGameVersion(__FILEW__, __LINE__);
    }
  }
}

PatchAddressAndSize
DrawScreenBackgroundPatch_1_09D::GetPatchAddressAndSize03() {
  /*
  * How to find patch locations:
  * 1. Search for the locations where the 7-bit null-terminated ASCII
  *    text "Panel\800BorderFrame" is used. There will be two
  *    addresses.
  * 2. Determine which one of the addresses is used for the right
  *    screen.
  */

  ::d2::GameVersion running_game_version = ::d2::game_version::GetRunning();

  switch (running_game_version) {
    case ::d2::GameVersion::k1_09D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x58FF0
          ),
          0x5909C - 0x58FF0
      );
    }

    case ::d2::GameVersion::k1_13C: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x270F1
          ),
          0x271AE - 0x270F1
      );
    }

    case ::d2::GameVersion::k1_13D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x6D1E1
          ),
          0x6D29E - 0x6D1E1
      );
    }

    case ::d2::GameVersion::kLod1_14D: {
      return PatchAddressAndSize(
          ::mapi::GameAddress::FromOffset(
              ::d2::DefaultLibrary::kD2Client,
              0x98733
          ),
          0x987DA - 0x98733
      );
    }

    default: {
      ExitOnUnsupportedGameVersion(__FILEW__, __LINE__);
    }
  }
}

} // namespace d2client
} // namespace sgd2fr
