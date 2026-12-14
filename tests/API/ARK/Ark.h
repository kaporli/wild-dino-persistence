#pragma once
// Minimal stand-in on the test include path only. No game code is loaded.
#include <ctime>
#include <string>
using DWORD = unsigned long;
inline DWORD threadId = 1;
inline DWORD GetCurrentThreadId() { return threadId; }
enum class EGetSparseClassDataMethod { ReturnIfNull };

struct Sparse {
    float interval = 3600;
    bool enabled = true;
    float& OutsideOriginalNPCVolumeStasisDestroyIntervalField() { return interval; }
    auto bAllowAutoUnstasisDestroyField() { return [this] { return enabled; }; }
};
struct APrimalDinoCharacter {
    int team = 5;
    bool stasis = true, tame = false, boss = false, dead = false;
    double entered = 0;
    Sparse* data = nullptr;
    int TargetingTeamField() { return team; }
    auto bStasised() { return [this] { return stasis; }; }
    double LastEnterStasisTimeField() { return entered; }
    Sparse* GetPrimalDinoCharacterSparseClassData(EGetSparseClassDataMethod) { return data; }
    bool BPIsTamed() { return tame; }
    bool IsBossDino() { return boss; }
    bool IsDeadOrDying() { return dead; }
};
namespace AsaApi {
enum class ServerStatus { Ready };
struct Stub {
    double now = 3700;
    double TimeSecondsField() { return now; }
    Stub* GetWorld() { return this; }
    ServerStatus GetStatus() { return ServerStatus::Ready; }
    void AddOnTimerCallback(const char*, void(*)()) {}
    void RemoveOnTimerCallback(const char*) {}
    bool SetHook(const char*, auto, auto) { return true; }
    void DisableHook(const char*, auto) {}
};
inline Stub stub;
inline Stub& GetApiUtils() { return stub; }
inline Stub& GetCommands() { return stub; }
inline Stub& GetHooks() { return stub; }
namespace Tools { inline std::string GetCurrentDir() { return "out"; } }
}
