#pragma once
#include "persistence/PlayerProfile.h"
#include <array>
#include <string>

class SaveStore
{
public:
    static constexpr int kMaxSlots = 3;

    SaveStore();

    std::array<RunRecord, kMaxSlots> slots(GameMode m) const;

    void push(const RunRecord& r);

    void clear(int slotIdx, GameMode m);
    void clearAll(GameMode m);

    void loadAll();

    void saveAll() const;

private:
    std::array<RunRecord, kMaxSlots> classic_{};
    std::array<RunRecord, kMaxSlots> endless_{};
    int classicCount_ = 0;
    int endlessCount_ = 0;

    static std::string pathFor(GameMode m);
    static std::string serialize(const RunRecord& r);
    static bool        deserialize(const std::string& line, RunRecord& out);

    std::array<RunRecord, kMaxSlots>& arr(GameMode m);
    int& countOf(GameMode m);
};
