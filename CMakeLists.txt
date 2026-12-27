cmake_minimum_required(VERSION 3.25)

project(PoketchCore LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

file(GLOB_RECURSE NITRO_SORCES
        CONFIGURE_DEPENDS
        runtime/src/nitro/*.c
)


file(GLOB_RECURSE SYSTEM_SORCES
        CONFIGURE_DEPENDS
        system/src/applications/poketch/*.c
        runtime/src/nitro/*.c
)

set(OVERLAY_SOURCES
        runtime/src/core/overlays/overlay_digital_watch.c
        runtime/src/core/overlays/overlay_stopwatch.c
        runtime/src/core/overlays/overlay_calculator.c
        runtime/src/core/overlays/overlay_memo_pad.c
        runtime/src/core/overlays/overlay_analog_watch.c
        runtime/src/core/overlays/overlay_dot_artist.c
        runtime/src/core/overlays/overlay_party_status.c
        runtime/src/core/overlays/overlay_friendship_checker.c
        runtime/src/core/overlays/overlay_dowsing_machine.c
        runtime/src/core/overlays/overlay_counter.c
        runtime/src/core/overlays/overlay_pedometer.c
        runtime/src/core/overlays/overlay_daycare_checker.c
        runtime/src/core/overlays/overlay_roulette.c
        runtime/src/core/overlays/overlay_coin_toss.c
        runtime/src/core/overlays/overlay_move_tester.c
        runtime/src/core/overlays/overlay_matchup_checker.c
        runtime/src/core/overlays/overlay_alarm_clock.c
        runtime/src/core/overlays/overlay_kitchen_timer.c
        runtime/src/core/overlays/overlay_marking_map.c
        runtime/src/core/overlays/overlay_berry_searcher.c
        runtime/src/core/overlays/overlay_color_changer.c
        runtime/src/core/overlays/overlay_calendar.c
        runtime/src/core/overlays/overlay_link_searcher.c
        runtime/src/core/overlays/overlay_trainer_counter.c
        runtime/src/core/overlays/overlay_pokemon_history.c
)


set(PLATINUM_SOURCES
        runtime/src/platinum/bg_window.c
        runtime/src/platinum/charcode.c
        runtime/src/platinum/comm_manager.c
        runtime/src/platinum/communication_system.c
        runtime/src/platinum/daycare_save.c
        runtime/src/platinum/field_system.c
        runtime/src/platinum/font.c
        runtime/src/platinum/font_manager.c
        runtime/src/platinum/graphics.c
        runtime/src/platinum/gx_layers.c
        runtime/src/platinum/heap.c
        runtime/src/platinum/map_header.c
        runtime/src/platinum/math_util.c
        runtime/src/platinum/message.c
        runtime/src/platinum/narc.c
        runtime/src/platinum/party.c
        runtime/src/platinum/pokedex.c
        runtime/src/platinum/pokemon_icon.c
        runtime/src/platinum/pokeradar.c
        runtime/src/platinum/poketch.c
        runtime/src/platinum/poketch_memory.c
        runtime/src/platinum/render_text.c
        runtime/src/platinum/rtc.c
        runtime/src/platinum/savedata_misc.c
        runtime/src/platinum/script_manager.c
        runtime/src/platinum/sound_playback.c
        runtime/src/platinum/special_encounter.c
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
        runtime/src/platinum/berry_patches.c
        runtime/src/platinum/pokemon.c
        runtime/src/platinum/trainer_info.c
        runtime/src/platinum/overlay005/daycare.c
        runtime/src/platinum/inlines.c
        runtime/src/platinum/game_overlay.c
        runtime/src/platinum/overlay006/radar_chain_records.c
)


set(CORE_SOURCES
        runtime/src/core/runtime.c
        runtime/src/core/rocket/rocket_state.c
        runtime/src/core/rocket/rocket.c
        runtime/src/core/nitroblaster/sdat/sdat_seqs.c
        runtime/src/core/nitroblaster/sdat/sdat_waves.c
        runtime/src/core/nitroblaster/sdat/sdat_instruments.c
        runtime/src/core/nitroblaster/nitroblaster.c
)

add_executable(poketchcore
        ${NITRO_SORCES}
        ${SYSTEM_SORCES}
        ${OVERLAY_SOURCES}
        ${PLATINUM_SOURCES}
        ${CORE_SOURCES}
        tests/main.c
        tests/win_audio.c
)


target_include_directories(poketchcore PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include/nitro
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include/platinum
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include/generated
        ${CMAKE_CURRENT_SOURCE_DIR}/system/include
        ${CMAKE_CURRENT_SOURCE_DIR}/system
)

target_compile_options(poketchcore PRIVATE
        -include ${CMAKE_SOURCE_DIR}/runtime/include/platinum/global.h
        -Wno-int-conversion
        -Wno-multichar
        -m32
)

target_link_options(poketchcore PRIVATE -m32)

target_link_libraries(poketchcore PRIVATE winmm m)
