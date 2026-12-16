cmake_minimum_required(VERSION 3.25)

project(PoketchCore LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

file(GLOB_RECURSE RUNTIME_STUB_SOURCES
        CONFIGURE_DEPENDS
        runtime/src/nitro/*.c
        runtime/src/nitrosystem/*.c
)

#add_library(poketchcore OBJECT
add_executable(poketchcore
        runtime/src/platinum/bg_window.c
        runtime/src/platinum/charcode.c
        runtime/src/platinum/comm_manager.c
        runtime/src/platinum/communication_system.c
        runtime/src/platinum/daycare_save.c
        runtime/src/platinum/field_system.c
        runtime/src/platinum/font.c
        runtime/src/platinum/font_manager.c
        runtime/src/platinum/game_options.c
        runtime/src/platinum/graphics.c
        runtime/src/platinum/gx_layers.c
        runtime/src/platinum/heap.c
        runtime/src/platinum/location.c
        runtime/src/platinum/map_header.c
        runtime/src/platinum/math_util.c
        runtime/src/platinum/message.c
        runtime/src/platinum/narc.c
        runtime/src/platinum/palette.c
        runtime/src/platinum/hardware_palette.c
        runtime/src/platinum/party.c
        runtime/src/platinum/persisted_map_features.c
        runtime/src/platinum/play_time.c
        runtime/src/platinum/pokedex.c
        runtime/src/platinum/pokedex_memory.c
        runtime/src/platinum/pokemon_icon.c
        runtime/src/platinum/pokeradar.c
        runtime/src/platinum/poketch.c
        runtime/src/platinum/poketch_memory.c
        runtime/src/platinum/render_text.c
        runtime/src/platinum/resource_collection.c
        runtime/src/platinum/rtc.c
        runtime/src/platinum/save_player.c
        runtime/src/platinum/savedata.c
        runtime/src/platinum/savedata_misc.c
        runtime/src/platinum/script_manager.c
        runtime/src/platinum/sound_playback.c
        runtime/src/platinum/sound_system.c
        runtime/src/platinum/special_encounter.c
        runtime/src/platinum/sprite.c
        runtime/src/platinum/sprite_resource.c
        runtime/src/platinum/string_gf.c
        runtime/src/platinum/sys_task.c
        runtime/src/platinum/sys_task_manager.c
        runtime/src/platinum/system.c
        runtime/src/platinum/system_vars.c
        runtime/src/platinum/text.c
        runtime/src/platinum/timer.c
        runtime/src/platinum/touch_pad.c
        runtime/src/platinum/touch_screen.c
        runtime/src/platinum/unk_02033200.c
        runtime/src/platinum/vars_flags.c
        runtime/src/platinum/sound.c
        runtime/src/platinum/sound_chatot.c
        runtime/src/platinum/chatot_cry.c
        runtime/src/platinum/berry_patches.c
        runtime/src/platinum/pokemon.c
        runtime/src/platinum/overlay005/daycare.c
        runtime/src/platinum/trainer_info.c
        runtime/src/platinum/inlines.c
        runtime/src/platinum/game_overlay.c
        runtime/src/platinum/overlay006/radar_chain_records.c
        system/src/applications/poketch/poketch_animation.c
        system/src/applications/poketch/poketch_button.c
        system/src/applications/poketch/poketch_graphics.c
        system/src/applications/poketch/poketch_map.c
        system/src/applications/poketch/poketch_system.c
        system/src/applications/poketch/poketch_task.c
        system/src/applications/poketch/alarm_clock/graphics.c
        system/src/applications/poketch/alarm_clock/main.c
        system/src/applications/poketch/analog_watch/graphics.c
        system/src/applications/poketch/analog_watch/main.c
        system/src/applications/poketch/backlight_toggle/graphics.c
        system/src/applications/poketch/backlight_toggle/main.c
        system/src/applications/poketch/berry_searcher/graphics.c
        system/src/applications/poketch/berry_searcher/main.c
        system/src/applications/poketch/calculator/graphics.c
        system/src/applications/poketch/calculator/main.c
        system/src/applications/poketch/calculator/value.c
        system/src/applications/poketch/calendar/graphics.c
        system/src/applications/poketch/calendar/main.c
        system/src/applications/poketch/coin_toss/graphics.c
        system/src/applications/poketch/coin_toss/main.c
        system/src/applications/poketch/color_changer/graphics.c
        system/src/applications/poketch/color_changer/main.c
        system/src/applications/poketch/counter/graphics.c
        system/src/applications/poketch/counter/main.c
        system/src/applications/poketch/daycare_checker/graphics.c
        system/src/applications/poketch/daycare_checker/main.c
        system/src/applications/poketch/digital_watch/graphics.c
        system/src/applications/poketch/dot_artist/graphics.c
        system/src/applications/poketch/dot_artist/main.c
        system/src/applications/poketch/dowsing_machine/graphics.c
        system/src/applications/poketch/dowsing_machine/main.c
        system/src/applications/poketch/friendship_checker/graphics.c
        system/src/applications/poketch/friendship_checker/main.c
        system/src/applications/poketch/kitchen_timer/graphics.c
        system/src/applications/poketch/kitchen_timer/main.c
        system/src/applications/poketch/link_searcher/graphics.c
        system/src/applications/poketch/link_searcher/main.c
        system/src/applications/poketch/marking_map/graphics.c
        system/src/applications/poketch/marking_map/main.c
        system/src/applications/poketch/matchup_checker/graphics.c
        system/src/applications/poketch/matchup_checker/main.c
        system/src/applications/poketch/memo_pad/graphics.c
        system/src/applications/poketch/memo_pad/main.c
        system/src/applications/poketch/move_tester/graphics.c
        system/src/applications/poketch/move_tester/main.c
        system/src/applications/poketch/party_status/graphics.c
        system/src/applications/poketch/party_status/main.c
        system/src/applications/poketch/pedometer/graphics.c
        system/src/applications/poketch/pedometer/main.c
        system/src/applications/poketch/pokemon_history/graphics.c
        system/src/applications/poketch/pokemon_history/main.c
        system/src/applications/poketch/roulette/graphics.c
        system/src/applications/poketch/roulette/main.c
        system/src/applications/poketch/stopwatch/graphics.c
        system/src/applications/poketch/stopwatch/main.c
        system/src/applications/poketch/trainer_counter/graphics.c
        system/src/applications/poketch/trainer_counter/main.c
        system/src/applications/poketch/unavailable/graphics.c
        system/src/applications/poketch/unused/1/graphics.c
        system/src/applications/poketch/unused/1/main.c
        system/src/applications/poketch/unused/2/graphics.c
        system/src/applications/poketch/unused/2/main.c
        system/src/applications/poketch/unused/3/graphics.c
        system/src/applications/poketch/unused/3/main.c
        system/src/applications/poketch/unused/4/graphics.c
        system/src/applications/poketch/unused/4/main.c
        tests/main.c
        tests/util/sleep.c
        tests/util/sleep.h
)

target_sources(poketchcore PRIVATE ${RUNTIME_STUB_SOURCES})

target_include_directories(poketchcore PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include/nitro
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include/nitrosystem
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include/platinum
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include/generated
        ${CMAKE_CURRENT_SOURCE_DIR}/system/include
        ${CMAKE_CURRENT_SOURCE_DIR}/system
)

target_compile_options(poketchcore PRIVATE
        "SHELL:-include ${CMAKE_SOURCE_DIR}/runtime/include/nitro/nitro/types.h"
        "SHELL:-include ${CMAKE_SOURCE_DIR}/runtime/include/platinum/pch/global_pch.h"
        -Wno-discarded-qualifiers
        -Wno-int-conversion
)


target_link_options(poketchcore PRIVATE)
