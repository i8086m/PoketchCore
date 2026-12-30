#pragma once


typedef enum FSOverlayID {
    poketch_digital_watch,
    poketch_stopwatch,
    poketch_calculator,
    poketch_memo_pad,
    poketch_analog_watch,
    poketch_dot_artist,
    poketch_party_status,
    poketch_friendship_checker,
    poketch_dowsing_machine,
    poketch_counter,
    poketch_pedometer,
    poketch_daycare_checker,
    poketch_roulette,
    poketch_coin_toss,
    poketch_move_tester,
    poketch_matchup_checker,
    poketch_alarm_clock,
    poketch_kitchen_timer,
    poketch_marking_map,
    poketch_berry_searcher,
    poketch_color_changer,
    poketch_calendar,
    poketch_link_searcher,
    poketch_trainer_counter,
    poketch_pokemon_history,
} FSOverlayID;


void Overlay_LoadByID(FSOverlayID overlayID);

void Overlay_UnloadByID(FSOverlayID overlayID);
