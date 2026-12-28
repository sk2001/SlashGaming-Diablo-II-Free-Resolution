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

#include "visible_rooms.hpp"

#include <algorithm>
#include <cstdint>
#include <vector>

#include <sgd2mapi.hpp>
#include "config.hpp"

namespace sgd2fr {
namespace {

// A room of the level layout, which exists whether it is loaded or not.
struct Room {
  std::uint8_t unknown_00[0x08];
  Room** near_rooms;           // 0x08
  std::uint8_t unknown_0C[0x0E - 0x0C];
  std::uint16_t client_load_count;  // 0x0E
  std::uint8_t unknown_10[0x2C - 0x10];
  std::int32_t near_rooms_count;    // 0x2C
  std::uint8_t* active_room;   // 0x30, null unless the room is loaded
  std::int32_t x;              // 0x34, in tiles
  std::int32_t y;
  std::int32_t width;
  std::int32_t height;
  std::uint8_t unknown_44[0x58 - 0x44];
  std::uint8_t* level;         // 0x58
};

static_assert(offsetof(Room, client_load_count) == 0x0E);
static_assert(offsetof(Room, near_rooms_count) == 0x2C);
static_assert(offsetof(Room, active_room) == 0x30);
static_assert(offsetof(Room, x) == 0x34);
static_assert(offsetof(Room, level) == 0x58);

struct LoadedRoom {
  int level_id;
  int x;
  int y;
};

using GetRoomOfUnitFunc = std::uint8_t* (__stdcall*)(void* unit);
using RoomDataFunc = void (__stdcall*)(
    void* act, int level_id, int x, int y, void* active_room);

template <typename T>
static T GameAt(int offset) {
  return reinterpret_cast<T>(
      ::mapi::GameAddress::FromOffset(
          ::d2::DefaultLibrary::kD2Client, offset
      ).raw_address());
}

static int LevelIdOf(const Room* room) {
  return *reinterpret_cast<const int*>(room->level + 0x1D0);
}

// The part of the world that the screen shows, in pixels.
struct View {
  int left;
  int top;
  int right;
  int bottom;
};

// Walls stand above their tiles: a room is loaded a little before it shows.
constexpr int kLoadMargin = 160;

// A room is kept further out, so that walking back and forth at the edge of
// the screen does not load and unload it over and over.
constexpr int kUnloadMargin = 480;

static bool IsShown(const View& view, const Room& room, int margin) {
  // Tiles are 160 by 80 pixels, drawn as diamonds.
  int left = (room.x - (room.y + room.height)) * 80;
  int right = (room.x + room.width - room.y) * 80;
  int top = (room.x + room.y) * 40;
  int bottom = (room.x + room.width + room.y + room.height) * 40;

  return left < view.right + margin && right > view.left - margin
      && top < view.bottom + margin && bottom > view.top - margin;
}

static void AddNearRooms(std::vector<Room*>& rooms, const Room& room) {
  if (room.near_rooms == nullptr) {
    return;
  }

  for (int i = 0; i < room.near_rooms_count; i += 1) {
    Room* near_room = room.near_rooms[i];

    if (near_room != nullptr
        && std::find(rooms.begin(), rooms.end(), near_room) == rooms.end()) {
      rooms.push_back(near_room);
    }
  }
}

// The part of the world that the screen shows. With a panel open, the game
// moves the view aside.
static View GetView() {
  static const auto x = GameAt<const int*>(0x3A520C);
  static const auto y = GameAt<const int*>(0x3A5208);
  static const auto width = GameAt<const int*>(0x3A5220);
  static const auto height = GameAt<const int*>(0x3A521C);
  static const auto shift = GameAt<const int*>(0x3A5214);

  int left = *x - *shift;

  return { left, *y, left + *width, *y + *height };
}

using GetNearRoomsFunc = void (__stdcall*)(
    std::uint8_t* active_room, std::uint8_t*** rooms, int* count);

/*
 * Replaces the game's call that lists the rooms whose tiles are drawn: it only
 * has the rooms around the player, so the other loaded rooms that the screen
 * shows are added. The list is made again each time, from rooms that exist.
 */
static void __stdcall GetDrawnRooms(
    std::uint8_t* active_room, std::uint8_t*** rooms, int* count) {
  static const auto get_near_rooms = GameAt<GetNearRoomsFunc>(0x219790);
  static std::vector<std::uint8_t*> drawn_rooms;

  get_near_rooms(active_room, rooms, count);

  Room* room = *reinterpret_cast<Room**>(active_room + 0x10);

  if (room == nullptr || *rooms == nullptr) {
    return;
  }

  drawn_rooms.assign(*rooms, *rooms + *count);

  std::vector<Room*> near_rooms = { room };
  AddNearRooms(near_rooms, *room);

  std::vector<Room*> candidates = near_rooms;

  for (Room* near_room : near_rooms) {
    AddNearRooms(candidates, *near_room);
  }

  View view = GetView();

  for (Room* candidate : candidates) {
    if (candidate->active_room == nullptr
        || !IsShown(view, *candidate, kLoadMargin)
        || std::find(
            drawn_rooms.begin(), drawn_rooms.end(), candidate->active_room)
                != drawn_rooms.end()) {
      continue;
    }

    drawn_rooms.push_back(candidate->active_room);
  }

  *rooms = drawn_rooms.data();
  *count = static_cast<int>(drawn_rooms.size());
}

static void PatchDrawnRooms() {
  static ::mapi::GamePatch patch = ::mapi::GamePatch::MakeGameBranchPatch(
      ::mapi::GameAddress::FromOffset(
          ::d2::DefaultLibrary::kD2Client, 0xDE85B
      ),
      ::mapi::BranchType::kCall,
      reinterpret_cast<void (*)()>(&GetDrawnRooms),
      5
  );

  patch.Apply();
}

} // namespace

void UpdateVisibleRooms() {
  static std::vector<LoadedRoom> loaded_rooms;
  static void* loaded_act = nullptr;

  if (!config::IsLoadVisibleRooms()) {
    return;
  }

  static const auto act_variable = GameAt<void**>(0x3A0634);
  static const auto player_variable = GameAt<void**>(0x3A6A70);
  static const auto get_room_of_unit = GameAt<GetRoomOfUnitFunc>(0x220BB0);
  static const auto add_room_data = GameAt<RoomDataFunc>(0x21A070);
  static const auto remove_room_data = GameAt<RoomDataFunc>(0x21A0C0);

  // Applying it again does nothing.
  PatchDrawnRooms();

  void* act = *act_variable;
  void* player = *player_variable;

  // The rooms of another act are unloaded with it.
  if (act != loaded_act) {
    loaded_rooms.clear();
    loaded_act = act;
  }

  if (act == nullptr || player == nullptr) {
    return;
  }

  std::uint8_t* active_room = get_room_of_unit(player);

  if (active_room == nullptr) {
    return;
  }

  Room* player_room = *reinterpret_cast<Room**>(active_room + 0x10);

  if (player_room == nullptr) {
    return;
  }

  // Those the game loads itself: the room of the player and those around it.
  std::vector<Room*> game_rooms = { player_room };
  AddNearRooms(game_rooms, *player_room);

  std::vector<Room*> candidates = game_rooms;

  for (Room* room : game_rooms) {
    AddNearRooms(candidates, *room);
  }

  View view = GetView();

  for (Room* room : candidates) {
    if (room->level == nullptr || room->client_load_count > 0
        || std::find(game_rooms.begin(), game_rooms.end(), room)
            != game_rooms.end()
        || !IsShown(view, *room, kLoadMargin)) {
      continue;
    }

    LoadedRoom loaded = { LevelIdOf(room), room->x, room->y };

    add_room_data(act, loaded.level_id, loaded.x, loaded.y, active_room);
    loaded_rooms.push_back(loaded);
  }

  for (auto it = loaded_rooms.begin(); it != loaded_rooms.end();) {
    auto is_this_room = [&it] (const Room* room) {
      return room->level != nullptr && room->x == it->x && room->y == it->y
          && LevelIdOf(room) == it->level_id;
    };

    // The game counts on the rooms around the player: they stay.
    if (std::any_of(game_rooms.begin(), game_rooms.end(), is_this_room)) {
      ++it;
      continue;
    }

    auto candidate = std::find_if(
        candidates.begin(), candidates.end(), is_this_room);

    // Only a room of the current layout is unloaded. One that is no longer
    // there belongs to another act or game, or is far away: the game crashes
    // if asked for it, and unloads it with the act. So it is just forgotten.
    if (candidate == candidates.end()
        || (*candidate)->client_load_count == 0) {
      it = loaded_rooms.erase(it);
      continue;
    }

    if (IsShown(view, **candidate, kUnloadMargin)) {
      ++it;
      continue;
    }

    remove_room_data(act, it->level_id, it->x, it->y, active_room);
    it = loaded_rooms.erase(it);
  }
}

} // namespace sgd2fr
