#include <cassert>
#include <iostream>
#include "../src/WildDinoPersistence.cpp"

int main() {
    Sparse data;
    Dino d;
    d.data = &data;
    static float observed;
    static int wakes;
    original = [](Dino* actor) {
        ++wakes;
        observed = actor->data ? actor->data->interval : 0;
    };
    auto expect = [&](float during) {
        const auto initial = data.interval;
        const int prior = wakes;
        onWake(&d);
        assert(wakes == prior + 1);
        assert(observed == during);
        assert(data.interval == initial);
    };
    expect(3600); // timer has not yet identified the game thread
    telemetry();
    expect(2592000);
    threadId = 2;
    expect(3600);
    threadId = 1;
    d.entered = 200;
    expect(3600);
    d.entered = 0;
    for (auto flag : {&d.tame, &d.boss, &d.dead}) {
        *flag = true;
        expect(3600);
        *flag = false;
    }
    d.team = 50000;
    expect(3600);
    d.team = 5;
    d.stasis = false;
    expect(3600);
    d.stasis = true;
    data.enabled = false;
    expect(3600);
    data.enabled = true;
    data.interval = 1200;
    expect(1200);
    data.interval = 3600;
    d.data = nullptr;
    expect(0);
    d.data = &data;
    original = [](Dino*) { throw std::runtime_error("test unwind"); };
    try { onWake(&d); assert(false); }
    catch (const std::runtime_error&) { assert(data.interval == 3600); }
    std::cout << "Wake eligibility, single dispatch and interval restoration passed\n";
}
