#pragma once

// SoE WSS 0.0.48 unified recipe mappings.
// Outcome IDs are raw marker values (not the legacy ID - 2 array index).
// Regenerate when CubeMain corruption properties change. For grouped properties,
// list each stat affected, not only the representative tooltip stat.
// The native property functions for dmg%, dmg-min, dmg-max and indestruct
// use the corresponding native damage/indestructible stat IDs.
namespace SoECorruption
{
    constexpr int TwiceCorruptedStat = 557;
    enum Category { Weapon, BodyArmor, Helmet, Boots, Gloves, Belt, Quiver, Shield, Ring, Amulet, CategoryCount, Unknown = -1 };
    static const char TypeCodes[CategoryCount][5] = { "weap", "tors", "helm", "boot", "glov", "belt", "misl", "shld", "ring", "amul" };

    struct Mapping
    {
        Category category;
        int outcomeId;
        int stats[6];
    };

    static const Mapping Mappings[] = {
        // weap
        { Weapon, 2, { 17, 18, -1, -1, -1, -1 } }, // dmg%
        { Weapon, 3, { 19, -1, -1, -1, -1, -1 } }, // att
        { Weapon, 4, { 424, -1, -1, -1, -1, -1 } }, // heal-hit
        { Weapon, 5, { 121, 123, -1, -1, -1, -1 } }, // att-demon, dmg-demon
        { Weapon, 6, { 91, -1, -1, -1, -1, -1 } }, // ease
        { Weapon, 7, { 80, -1, -1, -1, -1, -1 } }, // mag%
        { Weapon, 8, { 86, -1, -1, -1, -1, -1 } }, // heal-kill
        { Weapon, 9, { 138, -1, -1, -1, -1, -1 } }, // mana-kill
        { Weapon, 12, { 333, -1, -1, -1, -1, -1 } }, // pierce-fire
        { Weapon, 13, { 334, -1, -1, -1, -1, -1 } }, // pierce-ltng
        { Weapon, 14, { 335, -1, -1, -1, -1, -1 } }, // pierce-cold
        { Weapon, 15, { 336, -1, -1, -1, -1, -1 } }, // pierce-pois
        { Weapon, 16, { 105, -1, -1, -1, -1, -1 } }, // cast2
        { Weapon, 17, { 17, 18, 60, -1, -1, -1 } }, // dmg%, lifesteal
        { Weapon, 19, { 141, -1, -1, -1, -1, -1 } }, // deadly
        { Weapon, 20, { 93, -1, -1, -1, -1, -1 } }, // swing1
        { Weapon, 21, { 136, -1, -1, -1, -1, -1 } }, // crush
        { Weapon, 22, { 17, 18, 93, -1, -1, -1 } }, // dmg%, swing1
        { Weapon, 23, { 93, 136, -1, -1, -1, -1 } }, // crush, swing1
        { Weapon, 24, { 17, 18, 115, -1, -1, -1 } }, // dmg%, ignore-ac
        { Weapon, 25, { 17, 18, 141, -1, -1, -1 } }, // deadly, dmg%
        { Weapon, 26, { 17, 18, 19, -1, -1, -1 } }, // att, dmg%
        { Weapon, 27, { 127, -1, -1, -1, -1, -1 } }, // allskills
        { Weapon, 28, { 105, 329, -1, -1, -1, -1 } }, // cast2, extra-fire
        { Weapon, 29, { 105, 331, -1, -1, -1, -1 } }, // cast2, extra-cold
        { Weapon, 30, { 105, 330, -1, -1, -1, -1 } }, // cast2, extra-ltng
        { Weapon, 31, { 105, 332, -1, -1, -1, -1 } }, // cast2, extra-pois
        { Weapon, 77, { 122, 124, -1, -1, -1, -1 } }, // att-undead, dmg-undead
        { Weapon, 91, { 120, -1, -1, -1, -1, -1 } }, // dmg-ac
        // tors
        { BodyArmor, 7, { 80, -1, -1, -1, -1, -1 } }, // mag%
        { BodyArmor, 10, { 9, -1, -1, -1, -1, -1 } }, // mana
        { BodyArmor, 33, { 16, -1, -1, -1, -1, -1 } }, // ac%
        { BodyArmor, 35, { 99, -1, -1, -1, -1, -1 } }, // balance1
        { BodyArmor, 36, { 39, -1, -1, -1, -1, -1 } }, // res-fire
        { BodyArmor, 37, { 43, -1, -1, -1, -1, -1 } }, // res-cold
        { BodyArmor, 38, { 41, -1, -1, -1, -1, -1 } }, // res-ltng
        { BodyArmor, 39, { 45, -1, -1, -1, -1, -1 } }, // res-pois
        { BodyArmor, 41, { 238, -1, -1, -1, -1, -1 } }, // thorns/lvl
        { BodyArmor, 42, { 105, -1, -1, -1, -1, -1 } }, // cast1
        { BodyArmor, 43, { 76, -1, -1, -1, -1, -1 } }, // hp%
        { BodyArmor, 44, { 96, -1, -1, -1, -1, -1 } }, // move1
        { BodyArmor, 45, { 153, -1, -1, -1, -1, -1 } }, // nofreeze
        { BodyArmor, 46, { 34, -1, -1, -1, -1, -1 } }, // red-dmg
        { BodyArmor, 47, { 35, -1, -1, -1, -1, -1 } }, // red-mag
        { BodyArmor, 48, { 16, 152, -1, -1, -1, -1 } }, // ac%, indestruct
        { BodyArmor, 50, { 127, -1, -1, -1, -1, -1 } }, // allskills
        { BodyArmor, 51, { 39, 41, 43, 45, -1, -1 } }, // res-all
        { BodyArmor, 52, { 36, 472, -1, -1, -1, -1 } }, // red-dmg%, res-phys-max
        { BodyArmor, 53, { 39, 40, -1, -1, -1, -1 } }, // res-fire, res-fire-max
        { BodyArmor, 54, { 43, 44, -1, -1, -1, -1 } }, // res-cold, res-cold-max
        { BodyArmor, 55, { 41, 42, -1, -1, -1, -1 } }, // res-ltng, res-ltng-max
        { BodyArmor, 56, { 45, 46, -1, -1, -1, -1 } }, // res-pois, res-pois-max
        { BodyArmor, 62, { 504, -1, -1, -1, -1, -1 } }, // curse-effectiveness
        // helm
        { Helmet, 7, { 80, -1, -1, -1, -1, -1 } }, // mag%
        { Helmet, 8, { 86, -1, -1, -1, -1, -1 } }, // heal-kill
        { Helmet, 9, { 138, -1, -1, -1, -1, -1 } }, // mana-kill
        { Helmet, 33, { 16, -1, -1, -1, -1, -1 } }, // ac%
        { Helmet, 34, { 74, -1, -1, -1, -1, -1 } }, // regen
        { Helmet, 35, { 99, -1, -1, -1, -1, -1 } }, // balance1
        { Helmet, 36, { 39, -1, -1, -1, -1, -1 } }, // res-fire
        { Helmet, 37, { 43, -1, -1, -1, -1, -1 } }, // res-cold
        { Helmet, 38, { 41, -1, -1, -1, -1, -1 } }, // res-ltng
        { Helmet, 39, { 45, -1, -1, -1, -1, -1 } }, // res-pois
        { Helmet, 43, { 76, -1, -1, -1, -1, -1 } }, // hp%
        { Helmet, 45, { 153, -1, -1, -1, -1, -1 } }, // nofreeze
        { Helmet, 48, { 16, 152, -1, -1, -1, -1 } }, // ac%, indestruct
        { Helmet, 50, { 460, -1, -1, -1, -1, -1 } }, // max-power-charge
        { Helmet, 51, { 39, 41, 43, 45, -1, -1 } }, // res-all
        { Helmet, 52, { 36, 472, -1, -1, -1, -1 } }, // red-dmg%, res-phys-max
        { Helmet, 53, { 39, 40, -1, -1, -1, -1 } }, // res-fire, res-fire-max
        { Helmet, 54, { 43, 44, -1, -1, -1, -1 } }, // res-cold, res-cold-max
        { Helmet, 55, { 41, 42, -1, -1, -1, -1 } }, // res-ltng, res-ltng-max
        { Helmet, 56, { 45, 46, -1, -1, -1, -1 } }, // res-pois, res-pois-max
        { Helmet, 57, { 60, -1, -1, -1, -1, -1 } }, // lifesteal
        { Helmet, 58, { 62, -1, -1, -1, -1, -1 } }, // manasteal
        { Helmet, 59, { 504, -1, -1, -1, -1, -1 } }, // curse-effectiveness
        { Helmet, 62, { 241, -1, -1, -1, -1, -1 } }, // max-spirit
        // boot
        { Boots, 7, { 80, -1, -1, -1, -1, -1 } }, // mag%
        { Boots, 8, { 86, -1, -1, -1, -1, -1 } }, // heal-kill
        { Boots, 9, { 138, -1, -1, -1, -1, -1 } }, // mana-kill
        { Boots, 33, { 16, -1, -1, -1, -1, -1 } }, // ac%
        { Boots, 35, { 99, -1, -1, -1, -1, -1 } }, // balance1
        { Boots, 36, { 39, -1, -1, -1, -1, -1 } }, // res-fire
        { Boots, 37, { 43, -1, -1, -1, -1, -1 } }, // res-cold
        { Boots, 38, { 41, -1, -1, -1, -1, -1 } }, // res-ltng
        { Boots, 39, { 45, -1, -1, -1, -1, -1 } }, // res-pois
        { Boots, 40, { 27, -1, -1, -1, -1, -1 } }, // regen-mana
        { Boots, 44, { 96, -1, -1, -1, -1, -1 } }, // move1
        { Boots, 48, { 16, 152, -1, -1, -1, -1 } }, // ac%, indestruct
        { Boots, 49, { 109, -1, -1, -1, -1, -1 } }, // curse-res
        { Boots, 51, { 39, 41, 43, 45, -1, -1 } }, // res-all
        { Boots, 52, { 36, -1, -1, -1, -1, -1 } }, // red-dmg%
        { Boots, 53, { 39, 40, -1, -1, -1, -1 } }, // res-fire, res-fire-max
        { Boots, 54, { 43, 44, -1, -1, -1, -1 } }, // res-cold, res-cold-max
        { Boots, 55, { 41, 42, -1, -1, -1, -1 } }, // res-ltng, res-ltng-max
        { Boots, 56, { 45, 46, -1, -1, -1, -1 } }, // res-pois, res-pois-max
        { Boots, 60, { 79, -1, -1, -1, -1, -1 } }, // gold%
        { Boots, 61, { 7, -1, -1, -1, -1, -1 } }, // hp
        { Boots, 64, { 102, -1, -1, -1, -1, -1 } }, // block2
        { Boots, 67, { 20, -1, -1, -1, -1, -1 } }, // block
        { Boots, 92, { 118, -1, -1, -1, -1, -1 } }, // half-freeze
        // glov
        { Gloves, 2, { 17, 18, -1, -1, -1, -1 } }, // dmg%
        { Gloves, 3, { 19, -1, -1, -1, -1, -1 } }, // att
        { Gloves, 7, { 80, -1, -1, -1, -1, -1 } }, // mag%
        { Gloves, 9, { 138, -1, -1, -1, -1, -1 } }, // mana-kill
        { Gloves, 19, { 141, -1, -1, -1, -1, -1 } }, // deadly
        { Gloves, 20, { 93, -1, -1, -1, -1, -1 } }, // swing1
        { Gloves, 33, { 16, -1, -1, -1, -1, -1 } }, // ac%
        { Gloves, 36, { 39, -1, -1, -1, -1, -1 } }, // res-fire
        { Gloves, 37, { 43, -1, -1, -1, -1, -1 } }, // res-cold
        { Gloves, 38, { 41, -1, -1, -1, -1, -1 } }, // res-ltng
        { Gloves, 39, { 45, -1, -1, -1, -1, -1 } }, // res-pois
        { Gloves, 40, { 27, -1, -1, -1, -1, -1 } }, // regen-mana
        { Gloves, 42, { 105, -1, -1, -1, -1, -1 } }, // cast1
        { Gloves, 51, { 263, -1, -1, -1, -1, -1 } }, // skill-aoe
        { Gloves, 57, { 60, -1, -1, -1, -1, -1 } }, // lifesteal
        { Gloves, 58, { 62, -1, -1, -1, -1, -1 } }, // manasteal
        { Gloves, 60, { 79, -1, -1, -1, -1, -1 } }, // gold%
        { Gloves, 61, { 7, -1, -1, -1, -1, -1 } }, // hp
        { Gloves, 63, { 156, -1, -1, -1, -1, -1 } }, // pierce
        { Gloves, 64, { 102, -1, -1, -1, -1, -1 } }, // block1
        { Gloves, 65, { 20, -1, -1, -1, -1, -1 } }, // block
        { Gloves, 66, { 116, -1, -1, -1, -1, -1 } }, // reduce-ac
        { Gloves, 67, { 253, -1, -1, -1, -1, -1 } }, // max-frenzy-charge
        { Gloves, 92, { 118, -1, -1, -1, -1, -1 } }, // half-freeze
        // belt
        { Belt, 3, { 19, -1, -1, -1, -1, -1 } }, // att
        { Belt, 7, { 80, -1, -1, -1, -1, -1 } }, // mag%
        { Belt, 20, { 93, -1, -1, -1, -1, -1 } }, // swing1
        { Belt, 35, { 99, -1, -1, -1, -1, -1 } }, // balance1
        { Belt, 36, { 39, -1, -1, -1, -1, -1 } }, // res-fire
        { Belt, 37, { 43, -1, -1, -1, -1, -1 } }, // res-cold
        { Belt, 38, { 41, -1, -1, -1, -1, -1 } }, // res-ltng
        { Belt, 39, { 45, -1, -1, -1, -1, -1 } }, // res-pois
        { Belt, 41, { 238, -1, -1, -1, -1, -1 } }, // thorns/lvl
        { Belt, 42, { 302, -1, -1, -1, -1, -1 } }, // max-endurance-charge
        { Belt, 44, { 292, -1, -1, -1, -1, -1 } }, // cooldown-reduction
        { Belt, 49, { 109, -1, -1, -1, -1, -1 } }, // curse-res
        { Belt, 51, { 267, -1, -1, -1, -1, -1 } }, // skill-frequency
        { Belt, 52, { 36, 472, -1, -1, -1, -1 } }, // red-dmg%, res-phys-max
        { Belt, 60, { 105, -1, -1, -1, -1, -1 } }, // cast1
        { Belt, 63, { 156, -1, -1, -1, -1, -1 } }, // pierce
        { Belt, 65, { 0, 1, 2, 3, -1, -1 } }, // all-stats
        { Belt, 67, { 20, -1, -1, -1, -1, -1 } }, // block
        { Belt, 68, { 0, -1, -1, -1, -1, -1 } }, // str
        { Belt, 69, { 2, -1, -1, -1, -1, -1 } }, // dex
        { Belt, 70, { 3, -1, -1, -1, -1, -1 } }, // vit
        { Belt, 71, { 1, -1, -1, -1, -1, -1 } }, // enr
        { Belt, 72, { 40, 42, 44, 46, -1, -1 } }, // res-all-max
        { Belt, 92, { 118, -1, -1, -1, -1, -1 } }, // half-freeze
        // misl
        { Quiver, 2, { 17, 18, -1, -1, -1, -1 } }, // dmg%
        { Quiver, 3, { 19, -1, -1, -1, -1, -1 } }, // att
        { Quiver, 7, { 80, -1, -1, -1, -1, -1 } }, // mag%
        { Quiver, 12, { 333, -1, -1, -1, -1, -1 } }, // pierce-fire
        { Quiver, 14, { 335, -1, -1, -1, -1, -1 } }, // pierce-cold
        { Quiver, 20, { 93, -1, -1, -1, -1, -1 } }, // swing1
        { Quiver, 35, { 99, -1, -1, -1, -1, -1 } }, // balance2
        { Quiver, 36, { 39, -1, -1, -1, -1, -1 } }, // res-fire
        { Quiver, 37, { 43, -1, -1, -1, -1, -1 } }, // res-cold
        { Quiver, 38, { 41, -1, -1, -1, -1, -1 } }, // res-ltng
        { Quiver, 39, { 45, -1, -1, -1, -1, -1 } }, // res-pois
        { Quiver, 44, { 96, -1, -1, -1, -1, -1 } }, // move1
        { Quiver, 50, { 127, -1, -1, -1, -1, -1 } }, // allskills
        { Quiver, 51, { 39, 41, 43, 45, -1, -1 } }, // res-all
        { Quiver, 57, { 60, -1, -1, -1, -1, -1 } }, // lifesteal
        { Quiver, 58, { 62, -1, -1, -1, -1, -1 } }, // manasteal
        { Quiver, 60, { 79, -1, -1, -1, -1, -1 } }, // gold%
        { Quiver, 61, { 7, -1, -1, -1, -1, -1 } }, // hp
        { Quiver, 62, { 504, -1, -1, -1, -1, -1 } }, // curse-effectiveness
        { Quiver, 63, { 156, -1, -1, -1, -1, -1 } }, // pierce
        { Quiver, 66, { 116, -1, -1, -1, -1, -1 } }, // reduce-ac
        { Quiver, 74, { 21, -1, -1, -1, -1, -1 } }, // dmg-min
        { Quiver, 75, { 22, -1, -1, -1, -1, -1 } }, // dmg-max
        { Quiver, 76, { 115, -1, -1, -1, -1, -1 } }, // ignore-ac
        // shld
        { Shield, 7, { 80, -1, -1, -1, -1, -1 } }, // mag%
        { Shield, 35, { 99, -1, -1, -1, -1, -1 } }, // balance1
        { Shield, 36, { 39, -1, -1, -1, -1, -1 } }, // res-fire
        { Shield, 37, { 43, -1, -1, -1, -1, -1 } }, // res-cold
        { Shield, 38, { 41, -1, -1, -1, -1, -1 } }, // res-ltng
        { Shield, 39, { 45, -1, -1, -1, -1, -1 } }, // res-pois
        { Shield, 41, { 238, -1, -1, -1, -1, -1 } }, // thorns/lvl
        { Shield, 42, { 105, -1, -1, -1, -1, -1 } }, // cast1
        { Shield, 43, { 76, -1, -1, -1, -1, -1 } }, // hp%
        { Shield, 45, { 153, -1, -1, -1, -1, -1 } }, // nofreeze
        { Shield, 46, { 34, -1, -1, -1, -1, -1 } }, // red-dmg
        { Shield, 47, { 35, -1, -1, -1, -1, -1 } }, // red-mag
        { Shield, 48, { 16, 152, -1, -1, -1, -1 } }, // ac%, indestruct
        { Shield, 50, { 127, -1, -1, -1, -1, -1 } }, // allskills
        { Shield, 51, { 39, 41, 43, 45, -1, -1 } }, // res-all
        { Shield, 52, { 36, -1, -1, -1, -1, -1 } }, // red-dmg%
        { Shield, 53, { 39, 40, -1, -1, -1, -1 } }, // res-fire, res-fire-max
        { Shield, 54, { 43, 44, -1, -1, -1, -1 } }, // res-cold, res-cold-max
        { Shield, 55, { 41, 42, -1, -1, -1, -1 } }, // res-ltng, res-ltng-max
        { Shield, 56, { 45, 46, -1, -1, -1, -1 } }, // res-pois, res-pois-max
        { Shield, 61, { 7, -1, -1, -1, -1, -1 } }, // hp
        { Shield, 62, { 504, -1, -1, -1, -1, -1 } }, // curse-effectiveness
        { Shield, 64, { 102, -1, -1, -1, -1, -1 } }, // block2
        { Shield, 73, { 20, 102, -1, -1, -1, -1 } }, // block, block1
        // ring
        { Ring, 3, { 19, -1, -1, -1, -1, -1 } }, // att
        { Ring, 7, { 85, -1, -1, -1, -1, -1 } }, // addxp
        { Ring, 8, { 86, -1, -1, -1, -1, -1 } }, // heal-kill
        { Ring, 9, { 138, -1, -1, -1, -1, -1 } }, // mana-kill
        { Ring, 36, { 39, -1, -1, -1, -1, -1 } }, // res-fire
        { Ring, 37, { 43, -1, -1, -1, -1, -1 } }, // res-cold
        { Ring, 38, { 41, -1, -1, -1, -1, -1 } }, // res-ltng
        { Ring, 39, { 45, -1, -1, -1, -1, -1 } }, // res-pois
        { Ring, 42, { 264, -1, -1, -1, -1, -1 } }, // aura-effect
        { Ring, 44, { 253, -1, -1, -1, -1, -1 } }, // max-frenzy-charge
        { Ring, 46, { 34, -1, -1, -1, -1, -1 } }, // red-dmg
        { Ring, 47, { 35, -1, -1, -1, -1, -1 } }, // red-mag
        { Ring, 49, { 109, -1, -1, -1, -1, -1 } }, // curse-res
        { Ring, 51, { 265, -1, -1, -1, -1, -1 } }, // curse-effect
        { Ring, 52, { 460, -1, -1, -1, -1, -1 } }, // max-power-charge
        { Ring, 57, { 60, -1, -1, -1, -1, -1 } }, // lifesteal
        { Ring, 58, { 62, -1, -1, -1, -1, -1 } }, // manasteal
        { Ring, 60, { 105, -1, -1, -1, -1, -1 } }, // cast1
        { Ring, 61, { 7, -1, -1, -1, -1, -1 } }, // hp
        { Ring, 65, { 302, -1, -1, -1, -1, -1 } }, // max-endurance-charge
        { Ring, 68, { 0, -1, -1, -1, -1, -1 } }, // str
        { Ring, 69, { 2, -1, -1, -1, -1, -1 } }, // dex
        { Ring, 70, { 3, -1, -1, -1, -1, -1 } }, // vit
        { Ring, 71, { 1, -1, -1, -1, -1, -1 } }, // enr
        // amul
        { Amulet, 2, { 368, -1, -1, -1, -1, -1 } }, // maxcurse
        { Amulet, 7, { 85, -1, -1, -1, -1, -1 } }, // addxp
        { Amulet, 8, { 86, -1, -1, -1, -1, -1 } }, // heal-kill
        { Amulet, 9, { 138, -1, -1, -1, -1, -1 } }, // mana-kill
        { Amulet, 35, { 17, 18, -1, -1, -1, -1 } }, // dmg%
        { Amulet, 36, { 39, -1, -1, -1, -1, -1 } }, // res-fire
        { Amulet, 37, { 43, -1, -1, -1, -1, -1 } }, // res-cold
        { Amulet, 38, { 41, -1, -1, -1, -1, -1 } }, // res-ltng
        { Amulet, 39, { 45, -1, -1, -1, -1, -1 } }, // res-pois
        { Amulet, 42, { 265, -1, -1, -1, -1, -1 } }, // curse-effect
        { Amulet, 44, { 297, -1, -1, -1, -1, -1 } }, // item-increaseattr
        { Amulet, 45, { 153, -1, -1, -1, -1, -1 } }, // nofreeze
        { Amulet, 50, { 127, -1, -1, -1, -1, -1 } }, // allskills
        { Amulet, 51, { 264, -1, -1, -1, -1, -1 } }, // aura-effect
        { Amulet, 60, { 105, -1, -1, -1, -1, -1 } }, // cast1
        { Amulet, 62, { 504, -1, -1, -1, -1, -1 } }, // curse-effectiveness
        { Amulet, 63, { 156, -1, -1, -1, -1, -1 } }, // pierce
        { Amulet, 65, { 0, 1, 2, 3, -1, -1 } }, // all-stats
        { Amulet, 67, { 20, -1, -1, -1, -1, -1 } }, // block
        { Amulet, 68, { 0, -1, -1, -1, -1, -1 } }, // str
        { Amulet, 69, { 2, -1, -1, -1, -1, -1 } }, // dex
        { Amulet, 70, { 3, -1, -1, -1, -1, -1 } }, // vit
        { Amulet, 71, { 1, -1, -1, -1, -1, -1 } }, // enr
        { Amulet, 72, { 40, 42, 44, 46, -1, -1 } }, // res-all-max
    };

    inline const Mapping* Find(Category category, int outcomeId)
    {
        if (category == Unknown || outcomeId < 2)
            return nullptr;

        for (const auto& entry : Mappings)
            if (entry.category == category && entry.outcomeId == outcomeId)
                return &entry;
        return nullptr;
    }

    inline bool Affects(const Mapping* mapping, int stat)
    {
        if (!mapping || stat < 0)
            return false;
        for (int mappedStat : mapping->stats)
            if (mappedStat == stat)
                return true;
        return false;
    }
}
