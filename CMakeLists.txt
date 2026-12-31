cmake_minimum_required(VERSION 3.25)

project(PoketchCore LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)



file(GLOB_RECURSE RUNTIME_POKETCH_SOURCES
        CONFIGURE_DEPENDS
        src/poketch/*.c
)

set(RUNTIME_NITRO_SOURCES
        src/nitro/g2d/g2d_CellAnimation.c
        src/nitro/g2d/g2d_Load.c
        src/nitro/g2d/g2d_OAM.c
        src/nitro/gx/g2_oam.c
        src/nitro/gx/gx.c
        src/nitro/gx/gx_bgcnt.c
        src/nitro/gx/gx_load.c
        src/nitro/file.c
        src/nitro/memory.c
        src/nitro/pm.c
        src/nitro/uncompress.c
        src/nitro/vec_math.c
)

set(RUNTIME_PLATINUM_SOURCES
        src/platinum/bg_window.c
        src/platinum/daycare_save.c
        src/platinum/field_system.c
        src/platinum/font.c
        src/platinum/font_manager.c
        src/platinum/graphics.c
        src/platinum/gx_layers.c
        src/platinum/heap.c
        src/platinum/math_util.c
        src/platinum/message.c
        src/platinum/narc.c
        src/platinum/party.c
        src/platinum/pokemon_icon.c
        src/platinum/poketch.c
        src/platinum/poketch_memory.c
        src/platinum/render_text.c
        src/platinum/rtc.c
        src/platinum/sound_playback.c
        src/platinum/special_encounter.c
        src/platinum/string_gf.c
        src/platinum/sys_task.c
        src/platinum/sys_task_manager.c
        src/platinum/system.c
        src/platinum/text.c
        src/platinum/timer.c
        src/platinum/touch_screen.c
        src/platinum/unk_02033200.c
        src/platinum/berry_patches.c
        src/platinum/pokemon.c
        src/platinum/trainer_info.c
        src/platinum/daycare.c
        src/platinum/radar_chain_records.c
        src/platinum/game_data.c
        src/platinum/overlays.c
)

set(RUNTIME_CORE_SOURCES
        src/runtime.c
        src/rocket/rocket_state.c
        src/rocket/rocket.c
        src/nitroblaster/sdat/sdat_seqs.c
        src/nitroblaster/sdat/sdat_waves.c
        src/nitroblaster/sdat/sdat_instruments.c
        src/nitroblaster/nitroblaster.c
)

add_executable(poketchcore_win32
        ${RUNTIME_POKETCH_SOURCES}
        ${RUNTIME_NITRO_SOURCES}
        ${RUNTIME_PLATINUM_SOURCES}
        ${RUNTIME_CORE_SOURCES}
        tests/main.c
        tests/win_audio.c
)

target_include_directories(poketchcore_win32 PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/res
)

target_compile_options(poketchcore_win32 PRIVATE
        -include ${CMAKE_SOURCE_DIR}/src/global.h
        -Wno-int-conversion
        -Wno-multichar
        -m32
)

target_link_options(poketchcore_win32 PRIVATE -m32)

target_link_libraries(poketchcore_win32 PRIVATE winmm m)
