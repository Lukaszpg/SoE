# Map-hover crash — focused implementation scope (2026-11-29)

## Runtime confirmation of relevant caller

The user set a breakpoint on ProjectDiablo+0x2B43C0 and hovered the problematic map. At function entry, dword(ESP) = **0x102B3126**, matching the return from **0x102B3121: E8 9A 12 00 00, call 0x102B43C0**. No set-item exercise is required for this task.

This identifies the map-hover call path, NOT proof that the caller exclusively handles maps. Ordinary item paths sharing this caller must retain normal behavior. Other four known parent caller allocations and set formatter redirects are out of scope except for shared code affected by a patch.

Baseline re-read and disassembled: ProjectDiablo_State12_MultiAura_20261129.dll SHA256 d81f13c317ab64bd7c9c20346d29adf3363cda65326b1be933d1fc7695ccceb1; D2Client.dll SHA256 dd8bc6025de921216a97c17f97cd1a50fbb85926e838ec60e13451448836d906. Preferred bases PD 0x10000000, D2Client 0x6FAB0000, D2Win 0x6F8E0000. These are disk identities, not a fresh verification of the installed live bytes.

## Full relevant native path

| Stage | RVA (PD unless otherwise marked) | Capacity / evidence |
|---|---|---|
| Intermediate stat builder | +0x2B43C0, +0x2B440A, +0x2B441C | 1024 WCHAR; confirmed overflow in +0x2B4750 at +0x2B4ACA |
| Map-hover destination | +0x2B3114 / +0x2B3121 | [ESP+0x6048], 4096 WCHAR, memset 0x2000 bytes at +0x2B2268 |
| Prefix helper call | +0x2B3238 | +0x3A5A30 wraps resolved D2Client+0xBF5F0 via slot +0x5E0710 |
| Assembled tooltip | +0x2B2073 / +0x2B207B | [stable ESP+0x848], memset 0x1000 bytes = 2048 WCHAR |
| Final popup | +0x2B20AF / +0x2B20B6 | [stable ESP+0x3048], memset 0x1000 bytes = 2048 WCHAR |
| Optional augmentation | +0x2B3982 -> +0x2B0100 | May prepend text through local [EBP-0x2118] (copy at +0x2B0987, append at +0x2B09C7/+0x2B09D4, copy back +0x2B09E6); independently inspect if increasing final buffer |
| Final length clamp | +0x2B39A0/+0x2B39AA | compares length with 0x3FE, sets WCHAR at popup+0x7FE to NUL (1023 characters max) |
| Native popup submission | +0x2B39DA or +0x2B3A12 -> +0x324560 | D2Win resolver module index 4; table VA 0x104A8ACC first entry -10085, i.e. D2Win ordinal 10085 -> RVA +0x118F0 |
| Popup storage | D2Win+0x118F0 | rejects length >=0x400 at +0x11900/+0x11905; global 0x800-byte buffer RVA +0xC9E58, adjacent metadata starts +0xCA658 |

The original map call pushes 0 then 1 at +0x2B311B/+0x2B311D. In parent, [EBP+0xC] is zero, so +0x2B4447 takes the +0x2B4570 path: append stat text to caller destination, then invoke BHOnProperties through +0x2C4970. The other branches handle a non-null additional string, not used by this call.

The enclosing original tooltip function begins +0x2B2050, aligns ESP to 8 bytes, uses existing __chkstk at +0x2B205B with frame size 0x8044. Cookie at [ESP+0x8040] before saving registers and after popping registers; early return +0x2B3A33 checks [ESP+0x804C] before popping. The 4096-WCHAR map destination ends just below the cookie. Any expansion or relocation must respect these offsets and other adjacent locals. The assembled tooltip is populated with the map property text via +0x2B3238..+0x2B327E, followed by additional strings; final popup copy +0x2B37E0..+0x2B37F6 or localization delegate +0x2B37D0.

## D2Client prefix helper: additional required fix

PD+0x3A5A30 sets EDI to string pointer and calls [0x105E0710]. Resolver initialization +0x213DE7 via +0x325F60 and table 0x104AA104 first entry 0xBF5F0 identifies D2Client+0xBF5F0 statically. This path is not one of the set formatter hooks.

D2Client+0xBF5F0 allocates 0x80C bytes on stack, its temporary string starts at [ESP+0x18] after saved registers, initializes 0x3FF WCHARs plus initial WCHAR at +0xBF60A..+0xBF62C. The original caller text is appended to the prefixed scratch at +0xBF69E, then copied back to the input destination +0xBF6A6. Both are unbounded. Expanding the PD modifier generator alone would immediately expose this separate 1024-WCHAR buffer. Do not change the call to use a replacement renderer or omit original color semantics. Expand the native helper safely or adapt its specific map caller capacity contract.

## D2Win popup storage and native rendering

Three library copies D2Win.dll, D2Win(1).dll, D2Win(2).dll have the same bytes at the popup-storage and main draw routines inspected, same preferred base and export mapping; unrelated differences exist. Their SHA256 values:
- D2Win.dll: 377f6e44264dcbb2966dbea6576c3a9a4eda4f8b5babb627a0ba7532083c47d7
- D2Win(1).dll: ff5cbb956f1a419e0e76fc2df3be21065bbba894770b8de7cce8bc55ec453736
- D2Win(2).dll: b5b4459ba361398faf14f19c3a3cc0766bf853d5eb99bf548e926bf101c76f3d

D2Win+0x118F0 (ordinal 10085) obtains Unicode length at +0x118FA, checks length <0x400 at +0x11900, copies via +0x1190E into 0x6F9A9E58. If null/too long it clears 0x200 DWORDs via +0x11917/+0x11923, so removing the PD clamp alone would lead to blank popup rather than fix. Metadata at 0x6F9AA658..0x6F9AA668 must not be overwritten. Raw byte scan finds eight exact operands of 0x6F9A9E58 in each file, in instructions at RVAs +0x11909, +0x1191E, +0x13332, +0x133A8, +0x133D0, +0x133DC, +0x13549, +0x1A222. Other initialization lengths at +0x1332D (0x200 DWORDs) and +0x1A227 (0x400 WCHARs). The actual draw routine +0x133A0 uses the same global buffer and calls width/height and multiline drawing helpers. Need preserve the original global data layout, relocate buffer references (verify relocations/aliases), change capacity checks/clear loops together; not just edit the immediate limit. Live installed D2Win identity and renderer behavior beyond 1023 chars are not yet verified.

## Implementation scope and decision

User's priority: **stop map hover crash**. Do not require set-item breakpoint hits or unrelated callback qualification. Target the map caller's original native path and its necessary downstream dependencies. Preserve BH additions and all normal map modifier descriptions; no new silent truncation or bypass of security checks.

Suggested coordinated design (sizes are a proposal, not applied):
- Keep existing smaller-caller contracts; use a caller-scoped larger intermediate at +0x2B3121 with 4096 WCHAR logical capacity and real probed allocation; bound aggregate writes in the original formatter for this path, including damage/special writers if reached, reserve headroom for color prefixes and BH.
- Grow/rehome the map destination and both assembly buffers in +0x2B2050 with verified stack displacements, frame/probe/cookie adjustments and all direct consumers; the native D2Client prefix helper must accommodate any text passed through it.
- Assess optional PD+0x2B0100 and D2Client localization/copy paths when expanding final buffers. Align D2Win storage limit and PD's final clamp; verify actual rendering. Keep per-stat scratch capacities distinct from aggregate capacities. 4096/8192 are candidate intermediate/final limits, not guarantees.
- No patch in this qualification step. A single constant change would move corruption into the next stack buffer. A crash-only guard keeping the old 1023-character render limit would be a distinct temporary mitigation, not full longer-tooltip support.

Runtime test of the coordinated patch: use original problematic map (not a set item); ordinary map/rare/unique hover as regressions, with BH ranges both enabled and disabled. Inspect resulting text length and rendering; keep all /GS checks. The runtime capture proves the caller but does not prove exclusive map ownership, full rendering, or absence of every downstream hazard.


## Deployment contract — user requirement (2026-11-29)

All native changes for this fix must be delivered through the latest SoE **ProjectDiablo.dll**, including the changes to the D2Client and D2Win native tooltip functions. Leave the distributed D2Client.dll and D2Win.dll files unmodified on disk.

- Apply cross-module changes at runtime from ProjectDiablo's existing initialization/patch infrastructure, after the corresponding target module is loaded and before tooltip use. Resolve addresses by live module base + qualified RVA; check expected live instruction bytes, accounting for existing PD2 patches, before applying any modifications.
- Include the expanded D2Win popup storage in ProjectDiablo-owned writable memory (or another appropriately owned, process-lifetime runtime allocation); update the original D2Win references and capacity/initialization logic in memory. Preserve existing metadata, original rendering functions and ASLR/relocation correctness.
- Verify every required site and allocation before committing the coordinated changes. If a prerequisite fails, do not enable the expanded producer against the old smaller consumers; avoid partial installation. Restore page protections and ensure instruction-cache coherency for modified executable pages. No external loader or replacement renderer is required.
- Keep the State12/MultiAura and all other existing SoE modifications intact. Revalidate against the actual current ProjectDiablo build before implementation.
- **BH is separate:** change the open-source BH fork via PR #1 and compile BH.dll normally. Do not embed BH binary patches in ProjectDiablo. Coordinate its source-level capacity contracts with the native runtime changes and do not assume a larger buffer merely because the producer changed.

Deliverables: patched ProjectDiablo.dll plus independently maintained BH source/compiled BH.dll when needed. No replacement D2Client.dll or D2Win.dll. This is an implementation requirement, not evidence that runtime patching has already been implemented or tested.
