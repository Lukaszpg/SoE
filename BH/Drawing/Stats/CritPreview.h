#pragma once

// BH consumes the ABI exported by ProjectDiablo 0.0.83+. It must never
// recalculate critical strike chance or multiplier itself.
namespace CritPreview
{
    struct Values { DWORD chanceBP, multiplier, category, base; };
    typedef DWORD (__stdcall *Query)(DWORD, UnitAny*, DWORD, int, DWORD, Values*);
    static_assert(sizeof(Values) == 16, "SoE critical preview ABI v1");

    struct Row
    {
        std::string name;
        Values values;
        bool available;
    };

    // Route catalog: IDs identify the *damage* skill, not its casting parent.
    // -1 is a direct hit, -2 is a weapon-dependent basic attack, -3 is
    // deliberately unresolved or intrinsically ineligible. A nonnegative
    // value is a representative damaging missile (not a visual/DoT maker).
    // No chance, multiplier, attack category, or DoT flags are stored here.
    struct Route { int skill, missile; };
    static const Route routes[] = {
        // Throw and Left Hand Throw get their projectile category from Skills.txt.
        // Query the skill itself so a placeholder javelin cannot veto the preview.
        {0,-2},{1,-1},{2,-1},{4,-1},{5,-2},
        {6,27},{7,12},{10,-1},{11,40},{12,213},{14,-1},{15,38},
        {16,41},{20,205},{21,28},{22,1091},{24,-1},{25,43},
        {26,683},{27,85},{28,-3},{30,-1},{31,87},{32,-3},{34,-1},{35,206},
        {36,58},{38,56},{39,59},{41,872},{42,-3},{43,-1},{44,119},{45,91},
        {46,779},{47,62},{48,90},{49,1114},{50,-3},{51,69},{53,93},
        {55,1069},{56,101},{57,166},{59,159},{60,-3},{62,-3},{64,260},
        {67,114},{70,-3},{73,-1},{74,-1},{75,-3},{80,-3},{83,-3},
        {84,1067},{85,-3},{89,-3},{90,-3},{92,-3},{93,1071},{94,-3},{95,-3},
        {96,-1},{97,-1},{101,55},{102,-3},{106,-1},{107,-1},{111,-1},
        {112,92},{114,-3},{118,-3},{119,-3},{121,234},{126,-1},
        {133,-1},{139,-1},{140,702},{143,-1},{144,-1},{147,-1},{151,-1},
        {152,-1},{154,235},{221,-3},{222,-3},{225,457},{227,-3},
        {229,452},{230,958},{232,-1},{233,-1},{234,462},{237,-3},
        {238,-1},{239,-1},{240,477},{242,-1},{243,511},{244,481},{245,478},
        {247,-3},{248,-1},{249,580},{250,-1},{251,386},{253,722},{254,-1},
        {255,-1},{256,389},{257,392},{259,-1},{260,-1},{261,-3},{262,-3},
        {265,-1},{266,506},{268,-3},{269,-1},{270,-1},{271,-3},{272,-3},
        {273,-1},{274,-1},{275,-1},{276,-3},{277,552},{279,-3},{280,-1},
        {281,518},{306,495},{311,-3},{312,-1},{313,526},{336,120},{337,247},
        {338,208},{358,-1},{364,-1},{365,697},{366,-3},{369,696},{371,-1},
        {375,1033},{376,709},{378,-1},{380,-1},{381,713},{383,-3},
        {385,824},{386,825},{387,707},{392,715},{393,-1},{425,-1},
        {459,-3},{460,98},{461,757},{462,759},{463,159},{464,91},
        {484,777},{488,789},{489,839},{531,-3},{545,27},{586,710},{633,192}
    };

    inline sgptDataTable* Tables()
    {
        return p_D2COMMON_sgptDataTable ? *p_D2COMMON_sgptDataTable : nullptr;
    }
    inline SkillsTxt* SkillRecord(int id)
    {
        auto t = Tables();
        return t && t->pSkillsTxt && id >= 0 && static_cast<DWORD>(id) < t->dwSkillsRecs
            ? &t->pSkillsTxt[id] : nullptr;
    }
    inline std::string SkillName(int id, const char* fallback = nullptr)
    {
        if (fallback) return fallback;
        auto t = Tables();
        auto skill = SkillRecord(id);
        if (skill && t->pSkillDescTxt && skill->wSkillDesc < t->dwSkillDescRecs)
        {
            auto text = GetTblEntryByIndex(t->pSkillDescTxt[skill->wSkillDesc].wStrName, TBLOFFSET_STRING);
            if (text && *text) return UnicodeToAnsi(text);
        }
        switch (id) {
        case 385: return "Fire Arrow"; case 386: return "Cold Arrow"; case 545: return "Magic Arrow";
        case 459: return "Static Field"; case 460: return "Lightning"; case 461: return "Meteor";
        case 462: return "Fire Ball"; case 463: return "Blizzard"; case 464: return "Ice Blast";
        case 425: return "Whirlwind"; case 633: return "Bone Spear";
        default: return id >= 0 ? "Skill " + std::to_string(id) : "No selected skill";
        }
    }
    inline const Route* Find(int id)
    {
        for (const auto& r : routes) if (r.skill == id) return &r;
        return nullptr;
    }
    inline int BasicRoute(UnitAny* unit)
    {
        if (!unit || !unit->pInventory) return -3;
        if (D2COMMON_GetUnitState(unit, 139) || D2COMMON_GetUnitState(unit, 140)) return -1;
        auto weapon = D2COMMON_GetLeftHandWeapon(unit->pInventory);
        if (!weapon) return -1; // unarmed
        int type = D2COMMON_GetItemType(weapon);
        if (type <= 0) return -3;
        return D2COMMON_IsMatchingType(weapon, ITEM_TYPE_BOW)
            || D2COMMON_IsMatchingType(weapon, ITEM_TYPE_CROSSBOW) ? 0 : -1;
    }
    inline Row Preview(UnitAny* source, int skill, int route, bool summon, const char* label = nullptr)
    {
        Row row = { SkillName(skill, label), {}, false };
        if (route == -2) route = BasicRoute(source);
        if (route < -1 || !SkillRecord(skill)) return row;
        HMODULE module = GetModuleHandleA("ProjectDiablo.dll");
        auto query = module ? reinterpret_cast<Query>(GetProcAddress(module, "SoE_GetCritPreview")) : nullptr;
        if (query)
            row.available = query(1, source, skill, route, summon ? 1 : 0, &row.values) == 1;
        return row;
    }
    inline Row Preview(UnitAny* unit, int skill)
    {
        auto route = Find(skill);
        return Preview(unit, skill, route ? route->missile : -3, false);
    }

    struct PetAction { int origin, skill, route; const char* name; };
    // Provenance uses the actual skill chosen by the qualified summon damage
    // resolver. Do not mix owner skill 80 with skeletal mage missile 338, etc.
    // For ordinary summon attacks the game deliberately uses the origin skill.
    static const PetAction pets[] = {
        {28,488,789,"Strafe"},
        {32,32,-1,"Normal Attack"},{32,489,-1,"Power Strike"},{32,358,-1,"Splash"},
        {62,586,710,"Fire Ball"},
        {70,70,-1,"Normal Attack"},{70,393,-1,"Splash"},
        {75,75,-1,"Normal Attack"},
        {80,338,209,"Cold Missile"},{80,338,210,"Fire Missile"},{80,338,211,"Lightning Missile"},{80,338,-3,"Poison Missile"},
        {85,85,-1,"Normal Attack"},
        {89,484,777,"Bow Attack"},
        {90,90,-1,"Normal Attack"},
        {94,94,-1,"Normal Attack"},{94,531,-3,"Holy Fire pulse"},
        {95,95,-1,"Normal Attack"},{95,-1,-3,"Other revived skills"},
        {221,221,-1,"Normal Attack"},{221,387,707,"Splash"},
        {222,294,-3,"Poison attack"},
        {227,227,-1,"Normal Attack"},{227,393,-1,"Splash"},
        {237,237,-1,"Normal Attack"},{237,393,-1,"Splash"},
        {247,247,-1,"Normal Attack"},{247,358,-1,"Splash"},{247,326,-3,"Bear Smite"},
        {257,257,392,"Blade Sentinel"},
        {261,306,495,"Charged Bolt"},{262,281,518,"Wake of Fire"},
        {268,268,-1,"Normal Attack"},{268,358,-1,"Splash"},{268,-1,-3,"Copied skills"},
        {271,313,526,"Chain Lightning"},{272,311,-3,"Inferno"},
        {276,312,-1,"Corpse Explosion"},
        {279,279,-1,"Normal Attack"},{279,358,-1,"Splash"},
        {279,259,-1,"Fists of Fire"},{279,266,506,"Blade Fury"},{279,274,-1,"Blades of Ice"},
        {279,260,-1,"Dragon Claw"},{279,275,-1,"Dragon Flight"},{279,269,-1,"Claws of Thunder"},
        {279,265,-1,"Cobra Strike"},
        {279,270,-1,"Dragon Tail"},{279,273,-1,"Mind Blast"},{279,280,-1,"Royal Strike"},
        {279,-1,-3,"Other dynamic skills"},
        {366,392,715,"Lightning"},{383,337,247,"Fire Bolt"}
    };

    inline std::vector<Row> Player(UnitAny* player, int selected)
    {
        std::vector<Row> rows;
        for (const auto& p : pets)
            if (p.origin == selected) rows.push_back(Preview(player, p.skill, p.route, true, p.name));
        if (rows.empty()) rows.push_back(Preview(player, selected));
        // A single-action summon is presented by its selected skill name,
        // not its internal damage skill. Keep the actual damage-skill query
        // above unchanged; multi-action summons retain separate action labels.
        else if (rows.size() == 1) rows.front().name = SkillName(selected);
        return rows;
    }

    // Native Hireling.txt compiled record layout: validated against all 156
    // deployed hireling.bin rows. Intersect the configured class skills with
    // the unit's own innate skill list, not the player's or item proc lists.
    inline DWORD HireField(const BYTE* row, int offset)
    {
        DWORD value;
        memcpy(&value, row + offset, sizeof(value));
        return value;
    }
    inline std::vector<Row> Mercenary(UnitAny* merc, bool expansion)
    {
        std::vector<Row> rows;
        auto t = Tables();
        if (!merc || !t || !t->pHirelings || !t->dwHirelingsRecs || t->dwHirelingsRecs > 4096)
        {
            rows.push_back({"Mercenary skills", {}, false});
            return rows;
        }
        DWORD classId = merc->dwTxtFileNo == MERC_A5B ? static_cast<DWORD>(MERC_A5) : merc->dwTxtFileNo;
        std::set<int> configured;
        bool normal = false, found = false;
        for (DWORD i = 0; i < t->dwHirelingsRecs; ++i)
        {
            auto record = t->pHirelings + i * 0x118;
            if (HireField(record, 0) != (expansion ? 100u : 0u) || HireField(record, 8) != classId) continue;
            found = true;
            normal |= HireField(record, 0x64) > 0;
            for (int j = 0; j < 6; ++j)
            {
                DWORD id = HireField(record, 0x78 + j * 4);
                if (id > 0 && id < t->dwSkillsRecs) configured.insert(static_cast<int>(id));
            }
        }
        if (normal)
        {
            if (classId == MERC_A1) rows.push_back(Preview(merc, 336, 120, false, "Normal Attack"));
            else rows.push_back(Preview(merc, 0, -1, false, "Normal Attack"));
        }
        std::set<int> seen;
        bool hasList = merc->pInfo && merc->pInfo->pFirstSkill;
        unsigned limit = 0;
        for (auto s = hasList ? merc->pInfo->pFirstSkill : nullptr; s && limit++ < 512; s = s->pNextSkill)
        {
            if (!s->pSkillInfo || !s->skillLevel || s->itemGUID != -1) continue;
            int id = s->pSkillInfo->wSkillId;
            if (!configured.count(id) || !seen.insert(id).second) continue;
            auto route = Find(id);
            if (route) rows.push_back(Preview(merc, id, route->missile, false));
            else if (!s->pSkillInfo->dwFlags.bPassive && !s->pSkillInfo->dwFlags.bAura &&
                (s->pSkillInfo->bSrcDam || s->pSkillInfo->dwMinDam || s->pSkillInfo->dwMaxDam ||
                 s->pSkillInfo->dwEMin || s->pSkillInfo->dwEMax))
                rows.push_back(Preview(merc, id, -3, false));
        }
        if (!found || !hasList || limit >= 512 || rows.size() <= (normal ? 1u : 0u))
            rows.push_back({"Innate skills", {}, false});
        return rows;
    }
}
