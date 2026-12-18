#include "game_overlay.h"

#include "../src/applications/poketch/digital_watch/main.c"


#include <stdio.h>

#include "system.h"


#include "core/overlays/overlay_digital_watch.h"
#include "core/overlays/overlay_stopwatch.h"
#include "core/overlays/overlay_calculator.h"
#include "core/overlays/overlay_memo_pad.h"
#include "core/overlays/overlay_analog_watch.h"
#include "core/overlays/overlay_dot_artist.h"
#include "core/overlays/overlay_party_status.h"
#include "core/overlays/overlay_friendship_checker.h"
#include "core/overlays/overlay_dowsing_machine.h"
#include "core/overlays/overlay_counter.h"
#include "core/overlays/overlay_pedometer.h"
#include "core/overlays/overlay_daycare_checker.h"
#include "core/overlays/overlay_roulette.h"
#include "core/overlays/overlay_coin_toss.h"
#include "core/overlays/overlay_move_tester.h"
#include "core/overlays/overlay_matchup_checker.h"
#include "core/overlays/overlay_alarm_clock.h"
#include "core/overlays/overlay_kitchen_timer.h"
#include "core/overlays/overlay_marking_map.h"
#include "core/overlays/overlay_berry_searcher.h"
#include "core/overlays/overlay_color_changer.h"
#include "core/overlays/overlay_calendar.h"
#include "core/overlays/overlay_link_searcher.h"
#include "core/overlays/overlay_trainer_counter.h"
#include "core/overlays/overlay_pokemon_history.h"


void (*overlayInitalizers[])() = {
    [poketch_digital_watch] = DigitalWatch_Init, [poketch_stopwatch] = Stopwatch_Init, [poketch_calculator] = Calculator_Init,
    [poketch_memo_pad] = MemoPad_Init, [poketch_analog_watch] = AnalogWatch_Init, [poketch_dot_artist] = DotArtist_Init,
    [poketch_party_status] = PartyStatus_Init, [poketch_friendship_checker] = FriendshipChecker_Init, [poketch_dowsing_machine] = DowsingMachine_Init,
    [poketch_counter] = Counter_Init, [poketch_pedometer] = Pedometer_Init, [poketch_daycare_checker] = DaycareChecker_Init, [poketch_roulette] = Roulette_Init,
    [poketch_coin_toss] = CoinToss_Init, [poketch_move_tester] = MoveTester_Init, [poketch_matchup_checker] = MatchupChecker_Init,
    [poketch_alarm_clock] = AlarmClock_Init, [poketch_kitchen_timer] = KitchenTimer_Init, [poketch_marking_map] = MarkingMap_Init,
    [poketch_berry_searcher] = BerrySearcher_Init, [poketch_color_changer] = ColorChanger_Init, [poketch_calendar] = Calendar_Init,
    [poketch_link_searcher] = LinkSearcher_Init, [poketch_trainer_counter] = TrainerCounter_Init, [poketch_pokemon_history] = PokemonHistory_Init,
};


static char *Overlay_GetNameById(FSOverlayID overlay_id) {
    if (overlay_id == poketch_digital_watch) return "poketch_digital_watch";
    if (overlay_id == poketch_stopwatch) return "poketch_stopwatch";
    if (overlay_id == poketch_calculator) return "poketch_calculator";
    if (overlay_id == poketch_memo_pad) return "poketch_memo_pad";
    if (overlay_id == poketch_analog_watch) return "poketch_analog_watch";
    if (overlay_id == poketch_dot_artist) return "poketch_dot_artist";
    if (overlay_id == poketch_party_status) return "poketch_party_status";
    if (overlay_id == poketch_friendship_checker) return "poketch_friendship_checker";
    if (overlay_id == poketch_dowsing_machine) return "poketch_dowsing_machine";
    if (overlay_id == poketch_counter) return "poketch_counter";
    if (overlay_id == poketch_pedometer) return "poketch_pedometer";
    if (overlay_id == poketch_daycare_checker) return "poketch_daycare_checker";
    if (overlay_id == poketch_roulette) return "poketch_roulette";
    if (overlay_id == poketch_coin_toss) return "poketch_coin_toss";
    if (overlay_id == poketch_move_tester) return "poketch_move_tester";
    if (overlay_id == poketch_matchup_checker) return "poketch_matchup_checker";
    if (overlay_id == poketch_alarm_clock) return "poketch_alarm_clock";
    if (overlay_id == poketch_kitchen_timer) return "poketch_kitchen_timer";
    if (overlay_id == poketch_marking_map) return "poketch_marking_map";
    if (overlay_id == poketch_berry_searcher) return "poketch_berry_searcher";
    if (overlay_id == poketch_color_changer) return "poketch_color_changer";
    if (overlay_id == poketch_calendar) return "poketch_calendar";
    if (overlay_id == poketch_link_searcher) return "poketch_link_searcher";
    if (overlay_id == poketch_trainer_counter) return "poketch_trainer_counter";
    if (overlay_id == poketch_pokemon_history) return "poketch_pokemon_history";
    return "unknown";
}


void Overlay_LoadByID(const FSOverlayID overlayID, u32 unused) {
    printf("Initalizing overlay (id=%d, name=%s)\n", overlayID, Overlay_GetNameById(overlayID));
    overlayInitalizers[overlayID]();
}


void Overlay_UnloadByID(const FSOverlayID overlayID) {
    printf("Tearing down overlay (id=%d, name=%s)\n", overlayID, Overlay_GetNameById(overlayID));
}
