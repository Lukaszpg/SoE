# BH callback capacity follow-up — 2026-12-01

Baseline: ProjectDiablo_SocketTooltip_r6_FC4_Spirit_SP7_6.dll, SHA-256 `557aea265ec523460990a2810fa5e07af5abeeb71a0bdf0bfb27c07b1b0cf827`. Static disassembly only.

- Original parent +2B43C0 still uses 1024 WCHAR scratch; formatter +2B4750 retains two 256-WCHAR scratch regions. Direct 512-WCHAR formatter paths remain. The map-only caller +2B3121 now calls +65B5B5; it owns an 8192-WCHAR scratch and requests 4096 WCHAR at +65B606. Map damage shim +65B6FA reserves 0x800 bytes (1024 WCHAR) and calls the existing BH bridge +2C49A0 at +65B714. It does NOT pass the 4096-WCHAR aggregate to BH directly. Ordinary paths still exist. Property callback +2B4A50 still receives 256-WCHAR line scratch. The +2AFEAB parent destination is 256 WCHAR and its flags allow the +2B457F legacy property callback.
- Existing exports have no capacity argument. Conservative legacy whole-tooltip limit is 256 and damage aggregate limit 512; legacy property scratch is 256 for this qualified PD2 build. These limits can suppress optional annotations or damage lines on larger destinations; they are interim safeguards, not full expanded-buffer integration. New Sized exports accept the actual owner capacity including NUL. No native call site uses them yet. Future integration must preserve the stdcall ABI, route explicit sizes at all native call sites (including map-specific 1024 damage scratch and enlarged final output), and validate all callers before lifting the conservative legacy limits.
- BH-owned damage scratch now uses 256 WCHAR; internal formatting uses the actual capacity, bounded destination scans, atomic range replacement, and owned staging for optional annotations. Empty damage strings no longer index length-1. Set/unique row bounds and all three properties-table lookup bounds are checked. Removed the ignored IsBadReadPtr probe: it cannot establish object lifetime.
- Stash crash: archived BH.dll and BH(1).dll are byte-identical (SHA-256 `4173b0c2146c0001ebecfb8b10be73915daf3b933f1fd6e05b71f11992692998`). At RVA +26A76 there is a CALL spanning +26A79 (not an instruction boundary). Thus the reported runtime BH+26A79 does not map to the archived build assuming runtime base 04000000. Obtain exact runtime BH module base, binary, faulting instruction and call stack. The ignored IsBadReadPtr and unchecked indexes are plausible independent defects, not a confirmed diagnosis.
- This commit is source-only; no native DLL modified, no MSVC build or in-game testing performed. Keep PR draft. Verify boundary strings (empty, exactly full, missing NUL, range expansion), fake compendium set/unique search, normal items, map tooltip, damage-line preservation and BH options before deployment.

## Companion native bridge qualification and implementation

The new item-aware export `_BHOnPropertiesForItemSized@12` receives the actual item from the formatter's ESI, avoiding the selected-inventory global in the sized path. At +2B457F the branch to the callback occurs before ESI is repurposed as a text length; the map helper +65B5B5 also retains the item in ESI. Legacy callbacks remain unchanged at the ABI level. The cache's previousFlags comparison now uses ItemData flags consistently. Damage formatting preserves the base line when an optional annotation alone makes it too long.

A companion exact-baseline SP7_6 patch was generated and statically checked. It changes five existing call/jump displacements only, plus PE code-section sizing and a new 429-byte PIC bridge beyond the original image's virtual end. It resolves the new stdcall exports using the existing BH handle and GetProcAddress, preserving original callbacks as fallback if the new exports are absent. It does not patch BH.dll or native tooltip formatting again.

| Native site | New bridge RVA | Explicit capacity |
|---|---|---|
| +2B457F | +6DD053 | 256/512/1024 WCHAR based on traced parent caller (unknown -> 256) |
| +65B62A | +6DD08F | 8192 WCHAR (owner at +2B2261/+2B2268 zeroes 0x4000 bytes) |
| +65B6F5 | +6DD0BB | 512 or 1024 WCHAR from formatter [EBP+14h]; other sizes fall back |
| +65B714 | +6DD0D1 | 1024 WCHAR map damage scratch |
| +2B4A50 | +6DD114 | 256 WCHAR individual property scratch |

For the external +2ADEC4 path, use the smaller known destination (512) rather than assuming 1024. The new bridge uses relative calls and module-base-relative IAT/data accesses; original relocation entries are unmodified. Output DLL SHA-256: `6dcebd377ee2c9d9f1322e241bc2fdbb2787ec1555d92150401d52c3aabd81f4`. Source/patch manifest delivered separately; no in-game verification performed. Test with the new BH build and matching native patch together. The original MSVC Release|Win32 check for commit 6b66e77 passed; this follow-up requires its own CI result. PR remains draft.
