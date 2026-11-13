// SPDX-License-Identifier: MIT
#include "../button_test/ButtonLogic.h"
#include <assert.h>
#include <stdio.h>
#include <vector>

struct Rig {
  ButtonLogic logic;
  uint32_t now = 0;
  uint32_t session = 1;
  bool ready = true;
  bool failPress = false;
  int failReleases = 0;
  int disconnects = 0;
  std::vector<uint16_t> reports;
  bool send(uint16_t usage) {
    reports.push_back(usage);
    if (usage) return !failPress;
    if (failReleases > 0) { --failReleases; return false; }
    return true;
  }
  void disconnect() { ++disconnects; }
  void sample(bool down, uint32_t elapsed = 0) {
    now += elapsed;
    logic.update(now, down, ready, session, *this);
  }
  void arm() { sample(false); sample(false, 30); }
  void press() { sample(true); sample(true, 30); }
  void releasedTap() { sample(true, 60); }
};

int main() {
  {
    Rig r; r.arm(); r.sample(false, 1000);
    assert(r.reports.empty());
    r.press(); assert(r.reports == std::vector<uint16_t>{0xe9});
    r.sample(true, 59); assert(r.reports.size() == 1);
    r.sample(true, 1); assert((r.reports == std::vector<uint16_t>{0xe9, 0}));
    r.sample(true, 10000); assert(r.reports.size() == 2);
    r.arm(); r.press(); r.releasedTap(); assert(r.reports.size() == 4);
  }
  {
    Rig r; r.sample(true); r.sample(true, 5000);
    assert(r.reports.empty());
    r.arm(); r.press(); assert(r.reports.size() == 1);
  }
  {
    Rig r; r.arm();
    r.sample(true); r.sample(false, 10); r.sample(true, 10);
    r.sample(true, 29); assert(r.reports.empty());
    r.sample(true, 1); assert(r.reports.size() == 1);
    r.sample(false); r.sample(true, 5); r.releasedTap();
    assert(r.reports.size() == 2);
    r.sample(false); r.sample(true, 20); r.sample(true, 100);
    assert(r.reports.size() == 2);  // Release bounce does not re-arm.
  }
  {
    Rig r; r.ready = false; r.arm(); r.press();
    assert(r.reports.empty());
    r.ready = true; r.sample(true); r.sample(true, 1000);
    assert(r.reports.empty());
    r.arm(); r.press(); assert(r.reports.size() == 1);
  }
  {
    Rig r; r.arm(); r.press();
    r.ready = false; r.sample(true, 10);
    assert(r.disconnects == 1 && r.reports.size() == 1);
    ++r.session; r.ready = true; r.sample(true); r.sample(true, 1000);
    assert(r.reports.size() == 1);  // No stale release on the new link.
    r.arm(); r.press(); r.releasedTap(); assert(r.reports.size() == 3);
  }
  {
    Rig r; r.arm(); r.press(); ++r.session;
    r.sample(true, 1); r.sample(true, 1000);
    assert(r.disconnects == 0 && r.reports.size() == 1);
    r.arm(); r.press(); r.releasedTap(); assert(r.reports.size() == 3);
  }
  {
    Rig r; r.arm(); r.failPress = true; r.press();
    assert(r.disconnects == 1 && r.reports.size() == 1);
    r.sample(true, 1000); assert(r.reports.size() == 1);
  }
  {
    Rig r; r.arm(); r.press(); r.failReleases = 1;
    r.releasedTap(); assert(r.reports.size() == 2);
    r.sample(true, 9); assert(r.reports.size() == 2);
    r.sample(true, 1); assert(r.reports.size() == 3 && r.disconnects == 0);
  }
  {
    Rig r; r.arm(); r.press(); r.failReleases = 10;
    r.releasedTap(); r.sample(true, 10); r.sample(true, 10);
    assert(r.reports.size() == 4 && r.disconnects == 1);
    r.sample(true, 1000); assert(r.reports.size() == 4);
  }
  {
    Rig r; r.now = UINT32_MAX - 40; r.arm(); r.press(); r.releasedTap();
    assert((r.reports == std::vector<uint16_t>{0xe9, 0}));
  }
  {
    Rig r; r.arm(); r.press();
    r.sample(false); r.sample(false, 30); r.sample(true);
    r.sample(true, 30); r.sample(true, 1000);
    assert(r.reports.size() == 2);  // No queue while a tap is active.
  }
  {
    Rig r; r.now = UINT32_MAX - 100; r.arm(); r.press(); r.releasedTap();
    assert((r.reports == std::vector<uint16_t>{0xe9, 0}));
  }
  puts("12 button logic scenarios passed");
}
