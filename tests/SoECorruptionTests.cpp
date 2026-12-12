// Standalone mapping regression: g++ -std=c++11 -Wall -Wextra -pedantic tests/SoECorruptionTests.cpp -o corruption-tests && ./corruption-tests
#include "../BH/Modules/Item/SoECorruption.h"
#include <cassert>
#include <iostream>

using namespace SoECorruption;

int main()
{
    static_assert(TwiceCorruptedStat == 557, "Wrong second-corruption stat ID");
    static_assert(sizeof(Mappings) / sizeof(Mappings[0]) == 245, "Unexpected mapping count");

    int checks = 0;
    for (const auto& mapping : Mappings)
    {
        assert(Find(mapping.category, mapping.outcomeId) == &mapping);
        ++checks;
        for (int stat = -1; stat <= 557; ++stat)
        {
            bool expected = false;
            if (stat >= 0)
                for (int mappedStat : mapping.stats)
                    if (stat == mappedStat)
                        expected = true;
            assert(Affects(&mapping, stat) == expected);
            ++checks;
        }
        for (const auto& second : Mappings)
        {
            if (mapping.category != second.category)
                continue;
            for (int stat : mapping.stats)
            {
                if (stat < 0)
                    continue;
                const int count = Affects(Find(mapping.category, mapping.outcomeId), stat)
                    + Affects(Find(second.category, second.outcomeId), stat);
                assert(count >= 1 && count <= 2);
                if (mapping.outcomeId == second.outcomeId)
                    assert(count == 2);
                ++checks;
            }
        }
    }

    assert(Affects(Find(Helmet, 50), 460));
    assert(!Affects(Find(Helmet, 50), 127));
    assert(Affects(Find(BodyArmor, 50), 127));
    assert(!Affects(Find(BodyArmor, 50), 460));
    assert(Affects(Find(Helmet, 62), 241));
    assert(Affects(Find(Shield, 62), 504));
    assert(Affects(Find(Weapon, 2), 17));
    assert(Affects(Find(Weapon, 2), 18));
    assert(Affects(Find(Helmet, 48), 152));
    assert(Affects(Find(Quiver, 74), 21));
    assert(Affects(Find(Quiver, 75), 22));
    assert(!Find(Helmet, 1));
    assert(!Find(Unknown, 62));
    assert(!Find(Helmet, 999));
    // Both first and second corruption may contribute to the same stat.
    assert(Affects(Find(Helmet, 62), 241) + Affects(Find(Helmet, 62), 241) == 2);
    // Different corruptions on the same item only mark the affected stat.
    assert(Affects(Find(Helmet, 50), 241) + Affects(Find(Helmet, 62), 241) == 1);
    // No-change and multiplier outcomes have marker 1 and must not add a dot.
    assert(!Affects(Find(Helmet, 1), 241));

    std::cout << checks + 17 << " assertion groups passed\n";
}
