#include <atomic>
#include <fstream>
#include <stdexcept>
#include "API/ARK/Ark.h"

namespace {
using Dino = APrimalDinoCharacter;
constexpr auto hookName = "APrimalDinoCharacter.Unstasis()";
constexpr auto timerName = "WDP.Telemetry";
constexpr float normal = 3600.0f;
constexpr float extension = 30.0f * 86400.0f;
void (*original)(Dino*) = nullptr;
std::atomic<DWORD> gameThread{0};
unsigned long long calls=0, extended=0, errors=0;

void logLine(const char* event) noexcept {
    try {
        std::ofstream out(AsaApi::Tools::GetCurrentDir()+"/logs/WildDinoPersistence.log",std::ios::app);
        out << std::time(nullptr) << " " << event << " calls=" << calls
            << " interval_extended=" << extended << " errors=" << errors << '\n';
    } catch (...) {}
}

void telemetry() {
    if (AsaApi::GetApiUtils().GetStatus()!=AsaApi::ServerStatus::Ready) return;
    if (!gameThread.exchange(GetCurrentThreadId())) logLine("ready");
    static unsigned seconds=0;
    static unsigned long long reported=0;
    if (++seconds>=30) {
        seconds=0;
        if (reported!=extended+errors) {
            logLine("sample");
            reported=extended+errors;
        }
    }
}

float* eligibleInterval(Dino* d) {
    if (!d || d->TargetingTeamField()>=50000 || !d->bStasised()()) return nullptr;
    auto world=AsaApi::GetApiUtils().GetWorld();
    if (!world || world->TimeSecondsField()-d->LastEnterStasisTimeField()<normal-1.0) return nullptr;
    auto data=d->GetPrimalDinoCharacterSparseClassData(EGetSparseClassDataMethod::ReturnIfNull);
    if (!data || data->OutsideOriginalNPCVolumeStasisDestroyIntervalField()!=normal ||
        !data->bAllowAutoUnstasisDestroyField()() || d->BPIsTamed() ||
        d->IsBossDino() || d->IsDeadOrDying()) return nullptr;
    return &data->OutsideOriginalNPCVolumeStasisDestroyIntervalField();
}

struct ScopedInterval {
    float& value;
    float saved;
    explicit ScopedInterval(float& field) : value(field), saved(field) { value=extension; }
    ~ScopedInterval() { value=saved; }
};

void onWake(Dino* d) {
    if (GetCurrentThreadId()!=gameThread.load()) return original(d);
    ++calls;
    float* interval=nullptr;
    try { interval=eligibleInterval(d); }
    catch (const std::exception&) { if (++errors==1) logLine("lookup_failed"); }
    if (!interval) return original(d);
    // Sparse data is shared. Limit the change to this synchronous game-thread call.
    ScopedInterval guard(*interval);
    ++extended;
    original(d);
}
}
extern "C" __declspec(dllexport) void Plugin_Init() {
    AsaApi::GetCommands().AddOnTimerCallback(timerName,telemetry);
    try {
        if (!AsaApi::GetHooks().SetHook(hookName,&onWake,&original))
            throw std::runtime_error("Cannot hook dino unstasis");
    } catch (...) {
        AsaApi::GetCommands().RemoveOnTimerCallback(timerName);
        throw;
    }
    logLine("installed_3600_to_2592000");
}
extern "C" __declspec(dllexport) void Plugin_Unload() {
    gameThread.store(0);
    AsaApi::GetHooks().DisableHook(hookName,&onWake);
    AsaApi::GetCommands().RemoveOnTimerCallback(timerName);
    logLine("unloaded");
}
