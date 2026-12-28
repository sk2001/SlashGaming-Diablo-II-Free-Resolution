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

#include "config.hpp"

#include <array>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <optional>
#include <string>
#include <system_error>

#include <sgd2mapi.hpp>
#include <sgd2mapi_error.h>
#include <wchar.h>
#include <mjsoni/rapid_json_config_reader.hpp>
#include "compile_time_switch.hpp"
#include "helper/game_resolution.hpp"

namespace sgd2fr::config {
namespace {

// Global config entries.
constexpr std::string_view kGlobalEntryKey = "!!!Globals!!!";

constexpr std::string_view kConfigTabWidthKey = "Config Tab Width";
constexpr int kDefaultConfigTabWidth = 4;

// Main config entries.
constexpr std::string_view kMainEntryKey = "SlashGaming Diablo II Free Resolution";
constexpr std::string_view kMetaDataKey = "!!!Metadata (Do not modify)!!!";

// Note that this signifies the last version where the config formatting and
// entries were updated. These values do not need to change with respect to API
// file version!
constexpr std::string_view kMajorVersionAKey = "Major Version A";
constexpr int kMajorVersionAValue = 3;
constexpr std::string_view kMajorVersionBKey = "Major Version B";
constexpr int kMajorVersionBValue = 0;
constexpr std::string_view kMinorVersionAKey = "Minor Version A";
constexpr int kMinorVersionAValue = 1;
constexpr std::string_view kMinorVersionBKey = "Minor Version B";
constexpr int kMinorVersionBValue = 0;

// Resolution variables.
constexpr std::string_view kIngameResolutionsKey = "Ingame Resolutions";
constexpr std::array<std::string_view, 2> kDefaultIngameResolutions = {
  "640x480",
  "800x600"
};

constexpr std::string_view kMainMenuResolutionKey = "Main Menu Resolution";
constexpr std::string_view kDefaultMainMenuResolution = "800x600";

constexpr std::string_view kIngameResolutionModeKey = "Ingame Resolution Mode";
constexpr unsigned int kDefaultIngameResolutionMode = 0;

// Custom MPQ
constexpr ::std::string_view kCustomMpqPathKey =
    "Custom MPQ File";
constexpr ::std::string_view kDefaultCustomMpqPath =
    "SGD2FreeRes.mpq";

// Draw variables.
constexpr std::string_view kDefaultScreenBackgroundImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\D2MRStoneBack";

// Left screen border images
constexpr std::string_view kDefaultCustomLeftScreenBorderLeftImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\NeoD2MRFancyBorderInterfaceLeft";

constexpr std::string_view kDefaultCustomLeftScreenBorderTopImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\NeoD2MRFancyBorderTopLeft";

constexpr std::string_view kDefaultCustomLeftScreenBorderTopRightImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\NeoD2MRFancyBorderCornerTopLeft";

constexpr std::string_view kDefaultCustomLeftScreenBorderBottomImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\NeoD2MRFancyBorderBottomLeft";

constexpr std::string_view kDefaultCustomLeftScreenBorderBottomRightImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\NeoD2MRFancyBorderCornerBottomLeft";

// Right screen border images
constexpr std::string_view kDefaultCustomRightScreenBorderRightImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\NeoD2MRFancyBorderInterfaceRight";

constexpr std::string_view kDefaultCustomRightScreenBorderTopImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\NeoD2MRFancyBorderTopRight";

constexpr std::string_view kDefaultCustomRightScreenBorderTopLeftImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\NeoD2MRFancyBorderCornerTopRight";

constexpr std::string_view kDefaultCustomRightScreenBorderBottomImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\NeoD2MRFancyBorderBottomRight";

constexpr std::string_view kDefaultCustomRightScreenBorderBottomLeftImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\NeoD2MRFancyBorderCornerBottomRight";

constexpr std::string_view kDefaultScreenBorderHorizontalRibbonImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\D2MRFancyHorizontalBar";

constexpr std::string_view kDefaultScreenBorderVerticalRibbonImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\D2MRFancyVerticalBar";

// Interface Bar Background
constexpr std::string_view kDefaultInterfaceBarBackgroundCenterImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\D2MRFancyPanelInvertHorizontalBar";

constexpr std::string_view kDefaultInterfaceBarBackgroundLeftImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\D2MRFancyPanelInvertLeft";

constexpr std::string_view kDefaultInterfaceBarBackgroundRightImagePath =
    "data\\SGD2FreeResolution\\ui\\panel\\D2MRFancyPanelInvertRight";

constexpr std::string_view kIsScreenBorderFrameEnabledKey =
    "Enable Screen Border Frame?";
constexpr bool kDefaultIsScreenBorderFrameEnabled = true;

constexpr std::string_view kIsUseOriginalScreenBorderFrameKey =
    "Use Original Screen Border Frame?";
constexpr bool kDefaultIsUseOriginalScreenBorderFrame = false;

// Leaves the game world visible around the panels
constexpr std::string_view kIsTransparentScreenBackgroundKey =
    "Transparent Screen Background?";
constexpr bool kDefaultIsTransparentScreenBackground = false;

// Loads the rooms that a wide screen shows beyond those around the player
constexpr std::string_view kIsLoadVisibleRoomsKey = "Load Visible Rooms?";
constexpr bool kDefaultIsLoadVisibleRooms = false;

// Is 800 Interface Bar Enabled
constexpr std::string_view kIs800InterfaceBarEnabledKey =
    "Use 800 Interface Bar?";
constexpr bool kDefaultIs800InterfaceBarEnabled = true;

std::map<std::string, std::once_flag> once_flags_by_json_keys;

// The config file is named after this DLL, so that a renamed copy (such as the
// one that D2DX embeds) does not share its config with a regular installation.
std::filesystem::path DetermineConfigPath() {
  static constexpr const wchar_t* kDefaultConfigPath =
      L"SGD2FreeResolution.json";

  HMODULE module_handle = nullptr;
  BOOL is_module_found = GetModuleHandleExW(
      GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS
          | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
      reinterpret_cast<LPCWSTR>(&DetermineConfigPath),
      &module_handle
  );
  if (!is_module_found) {
    return kDefaultConfigPath;
  }

  wchar_t module_path[MAX_PATH];
  DWORD length = GetModuleFileNameW(module_handle, module_path, MAX_PATH);
  if (length == 0 || length >= MAX_PATH) {
    return kDefaultConfigPath;
  }

  std::filesystem::path name = std::filesystem::path(module_path).stem();
  if (_wcsicmp(name.c_str(), L"SGD2FreeRes") == 0) {
    return kDefaultConfigPath;
  }

  return name += L".json";
}

const std::filesystem::path& GetConfigPath() {
  static const std::filesystem::path kConfigPath = DetermineConfigPath();
  return kConfigPath;
}

template <typename ...Args>
std::once_flag& GetOnceFlag(const Args&... json_keys) {
  // Calculate concat key size.
  std::size_t concat_key_size = 0;
  for (const auto& json_key : { json_keys...}) {
    concat_key_size += json_key.length() + 1;
  }

  // Concat all keys together.
  std::string concat_key(concat_key_size, '\0');

  std::size_t i = 0;
  for (const auto& json_key : { json_keys...}) {
    concat_key += json_key;
    concat_key += static_cast<char>(i + 1);

    i = (i + 1) % 0x32;
  }

  return once_flags_by_json_keys[std::move(concat_key)];
}

template <typename ...Args>
void ResetOnceFlag(const Args&... json_keys) {
  // Calculate concat key size.
  std::size_t concat_key_size = 0;
  for (const auto& json_key : { json_keys...}) {
    concat_key_size += json_key.length() + 1;
  }

  // Concat all keys together.
  std::string concat_key(concat_key_size, '\0');

  std::size_t i = 0;
  for (const auto& json_key : { json_keys...}) {
    concat_key += json_key;
    concat_key += static_cast<char>(i + 1);

    i = (i + 1) % 0x32;
  }

  once_flags_by_json_keys.erase(std::move(concat_key));
}

bool AddMissingConfigEntries(
    mjsoni::RapidJsonConfigReader& config_reader
) {
  // Check that the actual config version is less than or equal to the expected
  // config version. If the actual is larger, then do not add any new entries.
  // If there are any breaking config changes, then the program will most
  // likely crash.
  int major_version_a = config_reader.GetIntOrDefault(
      std::numeric_limits<int>::min(),
      kMainEntryKey,
      kMetaDataKey,
      kMajorVersionAKey
  );

  if (major_version_a < kMajorVersionAValue) {
    major_version_a = kMajorVersionAValue;

    config_reader.SetDeepInt(
        kMajorVersionAValue,
        kMainEntryKey,
        kMetaDataKey,
        kMajorVersionAKey
    );

    config_reader.SetDeepInt(
        std::numeric_limits<int>::min(),
        kMainEntryKey,
        kMetaDataKey,
        kMajorVersionBKey
    );

    config_reader.SetDeepInt(
        std::numeric_limits<int>::min(),
        kMainEntryKey,
        kMetaDataKey,
        kMinorVersionAKey
    );

    config_reader.SetDeepInt(
        std::numeric_limits<int>::min(),
        kMainEntryKey,
        kMetaDataKey,
        kMinorVersionBKey
    );
  } else if (major_version_a > kMajorVersionAValue) {
    return true;
  }

  int major_version_b = config_reader.GetIntOrDefault(
      std::numeric_limits<int>::min(),
      kMainEntryKey,
      kMetaDataKey,
      kMajorVersionBKey
  );

  if (major_version_b < kMajorVersionBValue) {
    major_version_b = kMajorVersionBValue;

    config_reader.SetDeepInt(
        kMajorVersionBValue,
        kMainEntryKey,
        kMetaDataKey,
        kMajorVersionBKey
    );

    config_reader.SetDeepInt(
        std::numeric_limits<int>::min(),
        kMainEntryKey,
        kMetaDataKey,
        kMinorVersionAKey
    );

    config_reader.SetDeepInt(
        std::numeric_limits<int>::min(),
        kMainEntryKey,
        kMetaDataKey,
        kMinorVersionBKey
    );
  } else if (major_version_b > kMajorVersionBValue) {
    return true;
  }

  int minor_version_a = config_reader.GetIntOrDefault(
      std::numeric_limits<int>::min(),
      kMainEntryKey,
      kMetaDataKey,
      kMinorVersionAKey
  );

  if (minor_version_a < kMinorVersionAValue) {
    minor_version_a = kMinorVersionAValue;

    config_reader.SetDeepInt(
        kMinorVersionAValue,
        kMainEntryKey,
        kMetaDataKey,
        kMinorVersionAKey
    );

    config_reader.SetDeepInt(
        std::numeric_limits<int>::min(),
        kMainEntryKey,
        kMetaDataKey,
        kMinorVersionBKey
    );
  } else if (minor_version_a > kMinorVersionAValue) {
    return true;
  }

  int minor_version_b = config_reader.GetIntOrDefault(
      std::numeric_limits<int>::min(),
      kMainEntryKey,
      kMetaDataKey,
      kMinorVersionBKey
  );

  if (minor_version_b < kMinorVersionBValue) {
    minor_version_b = kMinorVersionBValue;

    config_reader.SetDeepInt(
        kMinorVersionBValue,
        kMainEntryKey,
        kMetaDataKey,
        kMinorVersionBKey
    );
  } else if (minor_version_b > kMinorVersionBValue) {
    return true;
  }

  // The user's config version is less or equal, so add defaults if missing.
  if (!config_reader.HasInt(kGlobalEntryKey, kConfigTabWidthKey)) {
    config_reader.SetDeepInt(
        kDefaultConfigTabWidth,
        kGlobalEntryKey,
        kConfigTabWidthKey
    );
  }

  if (!config_reader.HasVector(kMainEntryKey, kIngameResolutionsKey)) {
    config_reader.SetDeepArray(
        kDefaultIngameResolutions.cbegin(),
        kDefaultIngameResolutions.cend(),
        kMainEntryKey,
        kIngameResolutionsKey
    );
  }

  if (!config_reader.HasUnsignedInt(kMainEntryKey, kIngameResolutionModeKey)) {
    config_reader.SetDeepUnsignedInt(
        kDefaultIngameResolutionMode,
        kMainEntryKey,
        kIngameResolutionModeKey
    );
  }

  if (!config_reader.HasString(kMainEntryKey, kMainMenuResolutionKey)) {
    config_reader.SetDeepString(
        kDefaultMainMenuResolution.data(),
        kMainEntryKey,
        kMainMenuResolutionKey
    );
  }

  if constexpr (kIsLoadCustomMpq) {
    if (!config_reader.HasString(kMainEntryKey, kCustomMpqPathKey)) {
      config_reader.SetDeepString(
          kDefaultCustomMpqPath.data(),
          kMainEntryKey,
          kCustomMpqPathKey
      );
    }
  }

  if (!config_reader.HasBool(kMainEntryKey, kIsScreenBorderFrameEnabledKey)) {
    config_reader.SetDeepBool(
        kDefaultIsScreenBorderFrameEnabled,
        kMainEntryKey,
        kIsScreenBorderFrameEnabledKey
    );
  }

  if (!config_reader.HasBool(kMainEntryKey, kIsUseOriginalScreenBorderFrameKey)) {
    config_reader.SetDeepBool(
        kDefaultIsUseOriginalScreenBorderFrame,
        kMainEntryKey,
        kIsUseOriginalScreenBorderFrameKey
    );
  }

  if (!config_reader.HasBool(kMainEntryKey, kIsTransparentScreenBackgroundKey)) {
    config_reader.SetDeepBool(
        kDefaultIsTransparentScreenBackground,
        kMainEntryKey,
        kIsTransparentScreenBackgroundKey
    );
  }

  if (!config_reader.HasBool(kMainEntryKey, kIsLoadVisibleRoomsKey)) {
    config_reader.SetDeepBool(
        kDefaultIsLoadVisibleRooms,
        kMainEntryKey,
        kIsLoadVisibleRoomsKey
    );
  }

  if (!config_reader.HasBool(kMainEntryKey, kIs800InterfaceBarEnabledKey)) {
    config_reader.SetDeepBool(
        kDefaultIs800InterfaceBarEnabled,
        kMainEntryKey,
        kIs800InterfaceBarEnabledKey
    );
  }

  // Write to the config file any new default values.
  int indent_width = config_reader.GetInt(
      kGlobalEntryKey,
      kConfigTabWidthKey
  );

  return config_reader.Write(indent_width);
}

mjsoni::RapidJsonConfigReader ReadConfig(
    const std::filesystem::path& config_file_path
) {
  // Read the config file for processing, if all other conditions are good.
  mjsoni::RapidJsonConfigReader config_reader(config_file_path);

  bool is_read = config_reader.Read();
  if (!is_read) {
    ::Mapi_ExitOnGeneralError(
        L"Error",
        L"Failed to read config in %ls. The file may be missing read "
            L"permissions, or the config is not strictly JSON "
            L"compliant (such as containing a trailing comma after "
            L"the last resolution entry).",
        __FILEW__,
        __LINE__,
        config_file_path.c_str()
    );

    ::std::exit(0);
  }

  bool is_missing_entry_added = AddMissingConfigEntries(config_reader);
  if (!is_missing_entry_added) {
    ::Mapi_ExitOnGeneralError(
        L"Error",
        L"Failed add missing entries to the config in %ls.",
        __FILEW__,
        __LINE__,
        config_file_path.c_str()
    );

    std::exit(0);
  }

  return config_reader;
}

mjsoni::RapidJsonConfigReader& GetConfigReader() {
  static mjsoni::RapidJsonConfigReader config_reader =
      ReadConfig(GetConfigPath());
  return config_reader;
}

std::optional<int> GetDimensionFromString(std::string_view dimension_str) {
  constexpr std::string_view kWhitespace = " \t\r\n";

  std::size_t first_index = dimension_str.find_first_not_of(kWhitespace);
  if (first_index == std::string_view::npos) {
    return std::nullopt;
  }

  std::size_t last_index = dimension_str.find_last_not_of(kWhitespace);
  const char* first = dimension_str.data() + first_index;
  const char* last = dimension_str.data() + last_index + 1;

  int dimension = 0;
  auto [end, error] = std::from_chars(first, last, dimension);
  if (error != std::errc() || end != last || dimension <= 0) {
    return std::nullopt;
  }

  return dimension;
}

std::optional<Resolution> GetResolutionFromString(
    std::string_view resolution_str
) {
  std::size_t split_index = resolution_str.find('x');
  if (split_index == std::string_view::npos) {
    return std::nullopt;
  }

  std::optional<int> width = GetDimensionFromString(
      resolution_str.substr(0, split_index)
  );
  std::optional<int> height = GetDimensionFromString(
      resolution_str.substr(split_index + 1)
  );
  if (!width || !height) {
    return std::nullopt;
  }

  return Resolution{ *width, *height };
}

} // namespace

const std::vector<Resolution>& GetIngameResolutions() {
  static std::vector<Resolution> ingame_resolutions;
  static const std::vector<std::string> default_ingame_resolutions_str(
      kDefaultIngameResolutions.cbegin(),
      kDefaultIngameResolutions.cend()
  );

  std::call_once(
      GetOnceFlag(kMainEntryKey, kIngameResolutionsKey),
      [=] () {
        std::vector<std::string> ingame_resolutions_str = GetConfigReader()
            .GetVectorOrDefault<std::string>(
                default_ingame_resolutions_str,
                kMainEntryKey,
                kIngameResolutionsKey
            );

        std::set<Resolution> sorted_distinct_ingame_resolutions;

        for (const std::string& resolution_str : ingame_resolutions_str) {
          // Invalid entries are ignored.
          std::optional<Resolution> resolution =
              GetResolutionFromString(resolution_str);
          if (resolution) {
            sorted_distinct_ingame_resolutions.insert(*resolution);
          }
        }

        ingame_resolutions = std::vector(
            std::make_move_iterator(sorted_distinct_ingame_resolutions.begin()),
            std::make_move_iterator(sorted_distinct_ingame_resolutions.end())
        );
      }
  );

  return ingame_resolutions;
}

Resolution GetMainMenuResolution() {
  static Resolution main_menu_resolution;

  std::call_once(
      GetOnceFlag(kMainEntryKey, kMainMenuResolutionKey),
      [=] () {
        std::string main_menu_resolution_str = GetConfigReader()
            .GetStringOrDefault(
                kDefaultMainMenuResolution.data(),
                kMainEntryKey,
                kMainMenuResolutionKey
            );

        main_menu_resolution = GetResolutionFromString(
            main_menu_resolution_str
        ).value_or(
            GetResolutionFromString(kDefaultMainMenuResolution).value()
        );
      }
  );

  return main_menu_resolution;
}

unsigned int GetIngameResolutionMode() {
  static unsigned int ingame_resolution_mode;

  std::call_once(
      GetOnceFlag(kMainEntryKey, kIngameResolutionModeKey),
      [=] () {
        ingame_resolution_mode = GetConfigReader()
            .GetUnsignedInt(
                kMainEntryKey,
                kIngameResolutionModeKey
            );

        if (ingame_resolution_mode > GetMaxConfigResolutionId()) {
          ingame_resolution_mode = GetMinConfigResolutionId();
        }
      }
  );

  return ingame_resolution_mode;
}

void SetIngameResolutionMode(unsigned int resolution_mode) {
  ResetOnceFlag(kMainEntryKey, kIngameResolutionModeKey);

  GetConfigReader().SetDeepUnsignedInt(
          resolution_mode,
          kMainEntryKey,
          kIngameResolutionModeKey
      );

  WriteConfig();
}

::std::string_view GetCustomMpqPath() {
  static std::string custom_mpq_path;

  std::call_once(
      GetOnceFlag(kMainEntryKey, kCustomMpqPathKey),
      [=] () {
        custom_mpq_path = GetConfigReader()
            .GetString(
                kMainEntryKey,
                kCustomMpqPathKey
            );
      }
  );

  return custom_mpq_path;
}

std::string_view GetScreenBackgroundImagePath() {
  return kDefaultScreenBackgroundImagePath;
}

std::string_view GetCustomLeftScreenBorderLeftImagePath() {
  return kDefaultCustomLeftScreenBorderLeftImagePath;
}

std::string_view GetCustomLeftScreenBorderTopImagePath() {
  return kDefaultCustomLeftScreenBorderTopImagePath;
}

std::string_view GetCustomLeftScreenBorderTopRightImagePath() {
  return kDefaultCustomLeftScreenBorderTopRightImagePath;
}

std::string_view GetCustomLeftScreenBorderBottomImagePath() {
  return kDefaultCustomLeftScreenBorderBottomImagePath;
}

std::string_view GetCustomLeftScreenBorderBottomRightImagePath() {
  return kDefaultCustomLeftScreenBorderBottomRightImagePath;
}

std::string_view GetCustomRightScreenBorderRightImagePath() {
  return kDefaultCustomRightScreenBorderRightImagePath;
}

std::string_view GetCustomRightScreenBorderTopImagePath() {
  return kDefaultCustomRightScreenBorderTopImagePath;
}

std::string_view GetCustomRightScreenBorderTopLeftImagePath() {
  return kDefaultCustomRightScreenBorderTopLeftImagePath;
}

std::string_view GetCustomRightScreenBorderBottomImagePath() {
  return kDefaultCustomRightScreenBorderBottomImagePath;
}

std::string_view GetCustomRightScreenBorderBottomLeftImagePath() {
  return kDefaultCustomRightScreenBorderBottomLeftImagePath;
}

std::string_view GetScreenBorderHorizontalRibbonImagePath() {
  return kDefaultScreenBorderHorizontalRibbonImagePath;
}

std::string_view GetScreenBorderVerticalRibbonImagePath() {
  return kDefaultScreenBorderVerticalRibbonImagePath;
}

std::string_view GetInterfaceBarBackgroundCenterImagePath() {
  return kDefaultInterfaceBarBackgroundCenterImagePath;
}

std::string_view GetInterfaceBarBackgroundLeftImagePath() {
  return kDefaultInterfaceBarBackgroundLeftImagePath;
}

std::string_view GetInterfaceBarBackgroundRightImagePath() {
  return kDefaultInterfaceBarBackgroundRightImagePath;
}

bool IsScreenBorderFrameEnabled() {
  static bool is_screen_border_frame_enabled;

  std::call_once(
      GetOnceFlag(kMainEntryKey, kIsScreenBorderFrameEnabledKey),
      [=] () {
        is_screen_border_frame_enabled = GetConfigReader()
            .GetBool(
                kMainEntryKey,
                kIsScreenBorderFrameEnabledKey
            );
      }
  );

  return is_screen_border_frame_enabled;
}

bool IsUseOriginalScreenBorderFrame() {
  static bool is_use_screen_border_frame;

  std::call_once(
      GetOnceFlag(kMainEntryKey, kIsUseOriginalScreenBorderFrameKey),
      [=] () {
        is_use_screen_border_frame = GetConfigReader()
            .GetBool(
                kMainEntryKey,
                kIsUseOriginalScreenBorderFrameKey
            );
      }
  );

  return is_use_screen_border_frame;
}

bool IsTransparentScreenBackground() {
  static bool is_transparent_screen_background;

  std::call_once(
      GetOnceFlag(kMainEntryKey, kIsTransparentScreenBackgroundKey),
      [=] () {
        is_transparent_screen_background = GetConfigReader()
            .GetBool(
                kMainEntryKey,
                kIsTransparentScreenBackgroundKey
            );
      }
  );

  // The game is only made to draw the world under the panels in 1.14D.
  return is_transparent_screen_background
      && ::d2::game_version::GetRunning() == ::d2::GameVersion::kLod1_14D;
}

bool IsLoadVisibleRooms() {
  static bool is_load_visible_rooms;

  std::call_once(
      GetOnceFlag(kMainEntryKey, kIsLoadVisibleRoomsKey),
      [=] () {
        is_load_visible_rooms = GetConfigReader()
            .GetBool(kMainEntryKey, kIsLoadVisibleRoomsKey);
      }
  );

  // The addresses in the game are only known for 1.14D.
  return is_load_visible_rooms
      && ::d2::game_version::GetRunning() == ::d2::GameVersion::kLod1_14D;
}

bool Is800InterfaceBarEnabled() {
  static bool is_800_inteface_bar_enabled;

  std::call_once(
      GetOnceFlag(kMainEntryKey, kIs800InterfaceBarEnabledKey),
      [=] () {
        is_800_inteface_bar_enabled = GetConfigReader()
            .GetBool(
                kMainEntryKey,
                kIs800InterfaceBarEnabledKey
            );
      }
  );

  return is_800_inteface_bar_enabled;
}

bool LoadConfig() {
  GetConfigReader() = ReadConfig(GetConfigPath());
  once_flags_by_json_keys.clear();

  return true;
}

bool WriteConfig() {
  int indent_width = GetConfigReader().GetIntOrDefault(
      kDefaultConfigTabWidth,
      kGlobalEntryKey,
      kConfigTabWidthKey
  );

  return GetConfigReader().Write(indent_width);
}

} // namespace sgd2fr::config
