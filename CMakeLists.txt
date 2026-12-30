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
)


set(PLATINUM_SOURCES
        runtime/src/platinum/bg_window.c
        runtime/src/platinum/daycare_save.c
        runtime/src/platinum/field_system.c
        runtime/src/platinum/font.c
        runtime/src/platinum/font_manager.c
        runtime/src/platinum/graphics.c
        runtime/src/platinum/gx_layers.c
        runtime/src/platinum/heap.c
        runtime/src/platinum/math_util.c
        runtime/src/platinum/message.c
        runtime/src/platinum/narc.c
        runtime/src/platinum/party.c
        runtime/src/platinum/pokemon_icon.c
        runtime/src/platinum/poketch.c
        runtime/src/platinum/poketch_memory.c
        runtime/src/platinum/render_text.c
        runtime/src/platinum/rtc.c
        runtime/src/platinum/sound_playback.c
        runtime/src/platinum/special_encounter.c
        runtime/src/platinum/string_gf.c
        runtime/src/platinum/sys_task.c
        runtime/src/platinum/sys_task_manager.c
        runtime/src/platinum/system.c
        runtime/src/platinum/text.c
        runtime/src/platinum/timer.c
        runtime/src/platinum/touch_screen.c
        runtime/src/platinum/unk_02033200.c
        runtime/src/platinum/berry_patches.c
        runtime/src/platinum/pokemon.c
        runtime/src/platinum/trainer_info.c
        runtime/src/platinum/daycare.c
        runtime/src/platinum/radar_chain_records.c
        runtime/src/platinum/game_data.c
        runtime/src/platinum/overlays.c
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
        ${PLATINUM_SOURCES}
        ${CORE_SOURCES}
        tests/main.c
        tests/win_audio.c
)


target_include_directories(poketchcore PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include/nitro
        ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include/platinum
        ${CMAKE_CURRENT_SOURCE_DIR}/system/include
        ${CMAKE_CURRENT_SOURCE_DIR}/system
)

target_compile_options(poketchcore PRIVATE
        -include ${CMAKE_SOURCE_DIR}/runtime/include/nitro/types.h
        -Wno-int-conversion
        -Wno-multichar
        -m32
)

target_link_options(poketchcore PRIVATE -m32)

target_link_libraries(poketchcore PRIVATE winmm m)
