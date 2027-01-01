#include "platinum/overlays.h"

#include <stdio.h>

void DigitalWatch_NitroStaticInit();

void Stopwatch_NitroStaticInit();

void Calculator_NitroStaticInit();

void MemoPad_NitroStaticInit();

void AnalogWatch_NitroStaticInit();

void DotArtist_NitroStaticInit();

void PartyStatus_NitroStaticInit();

void FriendshipChecker_NitroStaticInit();

void DowsingMachine_NitroStaticInit();

void Counter_NitroStaticInit();

void Pedometer_NitroStaticInit();

void DaycareChecker_NitroStaticInit();

void Roulette_NitroStaticInit();

void CoinToss_NitroStaticInit();

void MoveTester_NitroStaticInit();

void MatchupChecker_NitroStaticInit();

void AlarmClock_NitroStaticInit();

void KitchenTimer_NitroStaticInit();

void MarkingMap_NitroStaticInit();

void BerrySearcher_NitroStaticInit();

void ColorChanger_NitroStaticInit();

void Calendar_NitroStaticInit();

void LinkSearcher_NitroStaticInit();

void TrainerCounter_NitroStaticInit();

void PokemonHistory_NitroStaticInit();

void (*overlayInitalizers[])() = {
    [poketch_digital_watch] = DigitalWatch_NitroStaticInit, [poketch_stopwatch] = Stopwatch_NitroStaticInit, [poketch_calculator] = Calculator_NitroStaticInit,
    [poketch_memo_pad] = MemoPad_NitroStaticInit, [poketch_analog_watch] = AnalogWatch_NitroStaticInit, [poketch_dot_artist] = DotArtist_NitroStaticInit,
    [poketch_party_status] = PartyStatus_NitroStaticInit, [poketch_friendship_checker] = FriendshipChecker_NitroStaticInit, [poketch_dowsing_machine] = DowsingMachine_NitroStaticInit,
    [poketch_counter] = Counter_NitroStaticInit, [poketch_pedometer] = Pedometer_NitroStaticInit, [poketch_daycare_checker] = DaycareChecker_NitroStaticInit, [poketch_roulette] = Roulette_NitroStaticInit,
    [poketch_coin_toss] = CoinToss_NitroStaticInit, [poketch_move_tester] = MoveTester_NitroStaticInit, [poketch_matchup_checker] = MatchupChecker_NitroStaticInit,
    [poketch_alarm_clock] = AlarmClock_NitroStaticInit, [poketch_kitchen_timer] = KitchenTimer_NitroStaticInit, [poketch_marking_map] = MarkingMap_NitroStaticInit,
    [poketch_berry_searcher] = BerrySearcher_NitroStaticInit, [poketch_color_changer] = ColorChanger_NitroStaticInit, [poketch_calendar] = Calendar_NitroStaticInit,
    [poketch_link_searcher] = LinkSearcher_NitroStaticInit, [poketch_trainer_counter] = TrainerCounter_NitroStaticInit, [poketch_pokemon_history] = PokemonHistory_NitroStaticInit,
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

void Overlay_LoadByID(const FSOverlayID overlayID) {
    printf("Loading %s (id=%d)\n", Overlay_GetNameById(overlayID), overlayID);
    overlayInitalizers[overlayID]();
}

void Overlay_UnloadByID(const FSOverlayID overlayID) {
}
