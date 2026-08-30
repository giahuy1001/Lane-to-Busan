#pragma once
#include "persistence/PlayerProfile.h"
#include <vector>
#include <string>

class RankingStore
{
public:
    static constexpr int kMaxOnDisk  = 100;
    static constexpr int kMaxVisible = 10;

    RankingStore();

    void loadAll();
    void saveAll() const;

    void submit(const RunRecord& r);

    std::vector<RunRecord> all(GameMode m) const;

    void clear(GameMode m);

private:
    std::vector<RunRecord> classic_;
    std::vector<RunRecord> endless_;

    static std::string pathFor(GameMode m);
    static std::string serialize(const RunRecord& r);
    static bool        deserialize(const std::string& line, RunRecord& out);

    static bool classicLess(const RunRecord& a, const RunRecord& b);
    static bool endlessLess(const RunRecord& a, const RunRecord& b);

    std::vector<RunRecord>& vec(GameMode m);
    const std::vector<RunRecord>& vec(GameMode m) const;
};
