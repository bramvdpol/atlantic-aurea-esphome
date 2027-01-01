// Test van het vasthouden van de stand rond ontdooien (pc, zonder ESPHome):
//   g++ -std=c++20 -Itest/mock test/test_ontdooien.cpp -o /tmp/t && /tmp/t
// Let op: de replay is "open loop": de gemeten aanvoer reageert niet op de
// gekozen stand. Hij toont de beslissingen van de regeling, niet het resultaat.
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
#define protected public
#include "../components/chofu_wp/chofu_wp.cpp"
#undef protected
uint32_t esphome::test_ms = 1000;
using esphome::test_ms;
using W = esphome::chofu_wp::ChofuWP;
static int fouten = 0;
#define CHECK(c) do { if (!(c)) { fouten++; printf("FOUT regel %d: %s\n", __LINE__, #c); } } while (0)

struct M { float aan, ret, hz; int s8, oud; };
// Aurea 5, 1-1-2027 16:50-17:14, elke 20 s: aanvoer, retour, Hz, ID3 byte 8, stand toen.
static const std::vector<M> LOG = {
#include "ontdooien_2027-01-01.inc"
};

static void init(W &w, int stand, float hold_min) {
  w.set_system_on(true); w.set_mode(W::MODE_AUTO); w.set_setpoint(37.0f);
  w.set_max_stand(10); w.set_step_interval(120000); w.set_down_interval(120000);
  w.set_dt_high(8); w.set_avg_window(120); w.set_deadband(2.5f); w.set_rise_limit(1.0f);
  w.set_setpoint_slew(1.0f); w.set_stop_delay(600000);
  w.set_defrost_hold((uint32_t) (hold_min * 60000));
  w.stand_ = stand;
}
static void stap(W &w, const M &m, int sec = 20) {
  for (int i = 0; i < sec; i += 5) {
    test_ms += 5000; w.last_valid_rx_ms_ = test_ms;
    w.t_supply_ = m.aan; w.t_return_ = m.ret; w.freq_ = m.hz; w.status8_ = m.s8; w.t_outside_ = 1;
    w.update();
  }
}
int main() {
  const M warm{36, 32, 61, 64, 0}, stil{31, 31.5, 0, 64, 0}, koud{15, 27, 90, 65, 0}, laag{28, 25, 61, 64, 0};
  { // Replay: oud gedrag klimt, nieuw gedrag niet
    W a, b; init(a, 7, 0); init(b, 7, 10);
    int ma = 0, mb = 0, k = 0;
    for (auto &m : LOG) {
      const uint32_t t = test_ms;   // beide op dezelfde klok
      stap(a, m); test_ms = t; stap(b, m);
      if (k++ % 6 == 0) printf("%4.0f min aanvoer %.1f %2.0f Hz | echt %d | oud %d | nieuw %d%s\n", (k - 1) / 3.0, m.aan, m.hz, m.oud, a.stand_, b.stand_, b.get_defrost_holding() ? " (vast)" : "");
      ma = std::max<int>(ma, a.stand_); mb = std::max<int>(mb, b.stand_); }
    CHECK(ma == 10); CHECK(mb == 7);
  }
  { // Compressorstop zonder ontdooien: na 3 min weer vrij, en niet opnieuw vast
    W w; init(w, 4, 10); stap(w, warm, 300); stap(w, stil, 60);
    CHECK(w.get_defrost_holding()); CHECK(w.stand_ == 4);
    stap(w, stil, 180); CHECK(!w.get_defrost_holding()); stap(w, stil, 300);
    CHECK(!w.get_defrost_holding()); CHECK(w.stand_ > 4);
  }
  { // Melding blijft hangen: na 15 min genegeerd, daarna weer bruikbaar
    W w; init(w, 4, 10); stap(w, warm, 300); stap(w, koud, 890); CHECK(w.get_defrost_holding()); CHECK(w.stand_ == 4);
    stap(w, koud, 60); CHECK(!w.get_defrost_holding()); stap(w, koud, 300); CHECK(!w.get_defrost_holding());
    stap(w, warm, 60); stap(w, koud, 30); CHECK(w.get_defrost_holding());
  }
  { // Na de wachttijd mag hij weer omhoog als de aanvoer echt te laag blijft
    W w; init(w, 4, 10); stap(w, warm, 300); stap(w, stil, 50); stap(w, koud, 240);
    stap(w, laag, 595); CHECK(w.stand_ == 4); stap(w, laag, 30); CHECK(w.stand_ == 5);
  }
  { // Omlaag mag tijdens herstel; zonder warmtevraag altijd
    W w; init(w, 6, 10); stap(w, warm, 300); stap(w, koud, 240); stap(w, M{43, 38, 61, 64, 0}, 300); CHECK(w.stand_ < 6);
    W v; init(v, 6, 10); stap(v, warm, 300); v.set_mode(W::MODE_CURVE); v.set_heating_limit(0); stap(v, koud, 200); CHECK(v.stand_ < 6);
  }
  { // Communicatie weg tijdens ontdooien: veilig naar 0 en fase gewist
    W w; init(w, 5, 10); stap(w, warm, 300); stap(w, koud, 60); test_ms += 61000; w.update();
    CHECK(w.stand_ == 0); CHECK(!w.get_defrost_holding());
  }
  { // Koude start: 0 Hz bij stand 1 is geen compressorstop
    W w; init(w, 0, 10); stap(w, M{25, 25, 0, 0, 0}, 300); CHECK(w.stand_ >= 1); CHECK(!w.get_defrost_holding());
  }
  printf(fouten ? "%d FOUTEN\n" : "alles goed\n", fouten);
  return fouten != 0;
}
