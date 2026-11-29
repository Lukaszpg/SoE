# Phase 3 — Latest build revalidation and scratch / callback qualification

Date: 2026-11-29. **Read-only analysis; no implementation.**

## Baseline revalidation

Newest available Library build selected: `ProjectDiablo_State12_MultiAura_20261129.dll` (5,294,080 bytes; SHA-256 `d81f13c317ab64bd7c9c20346d29adf3363cda65326b1be933d1fc7695ccceb1`). This identifies the analysis baseline, not a claim that the user's installed DLL matches it. Latest available D2Client(1).dll and BH(1).dll are byte-identical by SHA-256 to the prior audit inputs (see Phase 2).

Read-only PE section/RVA mapping validated all 34 Phase 1 manifest rows and all 31 Phase 2 manifest rows (28 ProjectDiablo and three D2Client), 65/65 successful, zero mismatches; some sites overlap. Compared old/new complete or inspected ranges below: zero differing bytes, end-exclusive VA ranges:
- 0x102B43C0–0x102B4596
- 0x102B4750–0x102B4BBD
- 0x103A4D60–0x103A4D90
- 0x102C4970–0x102C4A20
- 0x10323830–0x10323850
- 0x102EE7A0–0x102EF000

The earlier tooltip addresses remain applicable in this baseline. The old verifier is intentionally hash-specific; the new DLL has a different SHA-256 despite matching site bytes. This is not a blanket verification of all new patches or live hooks.

## New independent BH issue: false 256-WCHAR destination claim

Branch source `BH/Modules/Item/Item.cpp` (PR #1, head 58dfa72cfbcf3c1fd62f544522c32a08183aa0e8): BHOnDamagePropertyBuild declares wchar_t newDesc[128], passes it to BHOnPropertyBuild(newDesc,nStat,pItem,0). BHOnPropertyBuild uses 128-based remaining-space calculations for ordinary annotations but fake-compendium range reconstruction uses wchar_t szTemp[256] and wcscpy_s(wOut,256,szTemp). The actual destination may be only 128. A resulting string longer than 127 WCHARs can overrun newDesc. This is a statically identified contract defect, not a newly reproduced crash.

The original uploaded BH binary (preferred base 0x10000000) confirms:
- +0x99920: damage callback entry; frame 0x114 at +0x99923.
- +0x99CBB: lea eax,[ebp-0x104]; 0x100-byte region up to saved cookie [ebp-4].
- +0x99CC3: call +0x99D20 (property callback) with this local buffer.
- +0x9AF39: push 0x100; +0x9AF42: call copy routine (same path as source).
- +0x99CD5 and +0x99CE5: push 0x400 before original aggregate wcscat_s calls; these assume 1024 WCHARs regardless of real caller allocation.
The original BH binary is not a build of the preparatory PR; the branch changes aggregate appends but retains the false hard-coded size assumptions.

Required design: explicit actual capacity in internal property formatting, including BH-local newDesc; preserve exported ABI or provide negotiated capacity-aware exports and update all native call sites together. Build range strings in owned storage, verify complete length including NUL/color sequences, and handle insufficient capacity explicitly. Check secure-CRT return values; avoid empty-string indexing in damage formatting. Do not just replace all 128/256/1024 constants with a shared larger number.

## ProjectDiablo scratch and aggregate paths (latest baseline)

Normalize ESP to stable post-initialization value S after 0x102B47E1. Scratch A [S+0x20E0], scratch B [S+0x22E0], each 0x200 bytes (256 WCHARs). The frame cookie is at [S+0x24E4], with saved-register adjustment; do not watch a stale absolute stack address.

| VA | Operation | Actual destination / status |
|---|---|---|
| 0x102B47A3 | memset | scratch A, 0x200 bytes |
| 0x102B47B7 | memset | scratch B, 0x200 bytes |
| 0x102B493F | call 0x1031EF90 | scratch B; resolve delegate and qualify writes |
| 0x102B4A02 | call 0x102C49A0 | BH damage-property callback; aggregate ESI, not scratch A |
| 0x102B4A11 | call 0x103A4D40 | non-BH damage delegate; aggregate pointer forwarded, runtime target [0x105E0974] |
| 0x102B4A3B | call 0x102EE7A0 | six stack arguments, second is scratch A |
| 0x102B4A50 | call 0x102C49E0 | BH property callback; ECX is scratch A, EDX stat, stack item/param |
| 0x102B4A8F | call 0x10323830 | unbounded strcat onto scratch A; separate check needed |
| 0x102B4ACA | call 0x10323830 | confirmed overflowing aggregate append |
| 0x102B47FE | call 0x1031EF60 | special early-return aggregate output path; qualify delegate |

0x102EE7A0 explicitly pushes 0x100 at 0x102EE7F2 and 0x102EE874 in two custom branches before calling 0x10323860. Its fallback at 0x102EE8A5 calls 0x103A2DB0; this wrapper sets ESI to the output pointer and calls runtime-resolved [0x105E09B4]. The delegate is not qualified by static inspection of the wrapper alone. Likewise the special scratch delegate 0x1031EF90 uses [0x105EAC28], the early-return delegate 0x1031EF60 uses [0x105EA26C]. Resolve these live or by exact registration tracing before declaring all writes bounded.

**Correction to earlier scope:** Eight aggregate strcat sites are not the complete set of aggregate writers. BH/native damage formatting and the special early-return writer must also enforce actual remaining capacity. A nominal 1024 WCHAR BH append limit is unsafe for the known 512 WCHAR direct formatter callers; it is not a true pointer contract.

## D2Client static cross-module argument / owning allocation trace

All three original CALLs target D2Client+0x55B20; PD patch records still nominate 0x103A4D60. At the CALL opcode before execution:
- [ESP] item
- [ESP+4] output WCHAR pointer
- [ESP+8] capacity in WCHARs
- [ESP+0xC] flags, then three more stack args.
The seven stack arguments plus ECX are forwarded by PD+0x3A4D60. After entering that thunk, [ESP+8] is output and [ESP+0xC] capacity (return address shifts offsets); at PD+0x2B4750 *after its EBP prologue*, [EBP+0x10] output, [EBP+0x14] capacity.

All known direct original callers of D2Client+0x55F10 and +0x55FB0 lead to one enclosing tooltip function. Verified:
| Patched CALL RVA | Original helper | Owning helper CALL | Owner capacity | Owner buffer at stable ESP |
|---|---|---|---:|---|
| +0x55F9B | +0x55F10 | +0x93102 | 512 | +0x2BA0 |
| +0x56037 | +0x55FB0 | +0x930D5 | 512 | +0x2FA0 |
| +0x56097 | +0x55FB0 | +0x930D5 | 512 | +0x2FA0 |

Capacity pushes at D2Client+0x930BE and +0x930F5; initialization loops beginning +0x92ADE and +0x92AFE each initialize 0x200 WCHARs (0x400 bytes), adjacent buffers exactly 0x400 bytes apart. Both are consumed in final tooltip assembly: +0x9320D/+0x93214 and +0x9323E/+0x93245 call helper +0xBF5F0 and then +0x93222/+0x93253 indirectly append into owner [ESP+0x348]. These are original disk paths, not live qualification; other runtime hooks can redirect caller/callee paths. Do not confuse them with +0x560FB, a separate native intermediate call passing 0x400 WCHARs.

## Runtime qualification to perform next

Start exact installed build in x32dbg and enter a game (hooks registered). Inspect these CPU addresses (module-relative):
- D2Client.dll+55F9B
- D2Client.dll+56037
- D2Client.dll+56097

Record the actual CALL target/bytes for each. Expected from patch records: ProjectDiablo.dll+3A4D60; do not assume until seen. At a breakpoint on each opcode, record dword(esp+4), dword(esp+8), and the first seven stack DWORDs, plus caller/return chain. Expected capacity 0x200 in traced native paths. Use normal set-item tooltip paths, including equipped partial/full set and set comparison/compendium if available; exact triggers not yet qualified, and ordinary unique hover may not hit them. A non-hit is not proof of no caller.

To qualify native delegated writers, after representative stat descriptions have been displayed, evaluate dword(ProjectDiablo.dll+5E09B4), dword(ProjectDiablo.dll+5E0974), dword(ProjectDiablo.dll+5EAC28), dword(ProjectDiablo.dll+5EA26C). Zero means not resolved yet, not absence of writer. Record module+RVA for nonzero targets. These are pointer slots, not code breakpoints. Confirm actual live module mapping before disassembling.

Remaining: live hook integrity and delegated native writes; size-aware BH scratch/aggregate contracts (static defects identified, no fix); coordinated original-path implementation and runtime tests. Do not enlarge native constants until these boundaries are handled. No DLL or BH code changed in phase 3.


## Phase 3 continuation — native delegate resolution (static)

Reopened actual State12/MultiAura and D2Client files; SHA-256 matches the baseline above. Reran both byte manifests: 34/34 and 31/31, including all three CLIENT rows. No binary changed.

1.13c candidate native targets are established from first entries of the version-specific resolver tables. Verify the version index and actual resolved pointers live.

| ProjectDiablo wrapper VA | Resolver table VA | First entry / D2Client RVA | Live pointer slot VA |
|---|---|---|---|
| 0x1031EF60 | 0x1049AFA0 | 0x54880 | 0x105EA26C |
| 0x1031EF90 | 0x1049B5E0 | 0x54780 | 0x105EAC28 |
| 0x103A4D40 | 0x104A8F7C | 0x54280 | 0x105E0974 |
| 0x103A2DB0 | 0x104A8E84 | 0x54E10 | 0x105E09B4 |

Resolver evidence: 0x1031EF6F and 0x1031EF9F load indexed table entries. Damage pointer initialized at 0x102135E7 via 0x1031EFC0 (table lookup 0x1031F054); native property pointer at 0x10213CC7 via 0x10324FD0 (table lookup 0x10325064).

Native D2Client disassembly (preferred base 0x6FAB0000):
- +0x54280: damage writer; 256-WCHAR local scratch initialized +0x54291/+0x54295 and cleared +0x542B0/+0x542B9. Formatting calls pass 0x100. At +0x54651/+0x54654/+0x54658 appends scratch to external aggregate pointer from [EBP+0xC] without an aggregate capacity argument.
- +0x54E10: stat formatter uses ESI as output, zeroes it at +0x54E1C; separate 256-WCHAR local scratch +0x54F8B/+0x54F8F. Calls +0x54FD2 and +0x54FDC copy/append into scratch without explicit size; +0x54FF3/+0x54FF7 prepare output copy.
- +0x54780: special property writer, internal 128-WCHAR scratch at +0x5478A/+0x5478E; repeated unbounded appends +0x54820, +0x5482A, +0x54834, +0x5483E, +0x54850, +0x54858; appends to external output at +0x54865.
- +0x54880: early-return aggregate writer; two internal 128-WCHAR buffers initialized at +0x54890/+0x54897 and +0x548AE/+0x548B2; appends generated text to external destination at +0x54A65. Outside eight ordinary PD append sites.
- Separate native +0x55B20 has two 128-WCHAR scratch buffers (+0x55B30/+0x55B34, +0x55B4E/+0x55B55). Original +0x560FB call is not one of the three registered forwarding calls; inspect live separately.

512-WCHAR owning allocations independently verified: loops +0x92ADE..+0x92AFC and +0x92AFE..+0x92B1C use 2-byte stride, 0x200 iterations. Static sizes agree with nominal capacity.

### Runtime checks — no crash required

Pause initialized game. Inspect D2Client+0x55F9B, +0x56037, +0x56097, +0x560FB. Record actual CALL target module+RVA and bytes. First three expected PD+0x3A4D60; fourth originally D2Client+0x55B20. Inspection does not require paths to execute.

Optional breakpoint before one of the first three CALLs: use ordinary set items, not crashing item; evaluate dword(esp+4) destination, dword(esp+8) capacity (expected 0x200). At forwarding thunk entry use dword(esp+8) and dword(esp+0xC). Non-hit is not evidence of an invalid hook.

Read four live pointer slots above (PD base plus RVA) after representative damage/property descriptions; zero in lazy slot means not initialized. Record resolved targets. No debugger writes or security-cookie bypass.

**Disposition:** Native writer paths are statically identified; maximum line lengths and live hook identity still need qualification. Coordinated capacity-aware handling of native delegates, BH scratch mismatch, and aggregate callbacks is required. No binary or BH source patch applied.


## Runtime capture — 2026-11-29

User supplied eight x32dbg screenshots of the initialized game (19:09:55–19:11:06 local). The observed module bases are D2Client 0x6FAB0000 and ProjectDiablo 0x10000000. All four rel32 targets were independently recomputed from the captured bytes.

| CALL RVA (D2Client) | Live VA | Live bytes | Decoded target |
|---|---|---|---|
| +0x55F9B | 0x6FB05F9B | E8 C0 ED 89 A0 | 0x103A4D60 (PD+0x3A4D60) |
| +0x56037 | 0x6FB06037 | E8 24 ED 89 A0 | 0x103A4D60 (PD+0x3A4D60) |
| +0x56097 | 0x6FB06097 | E8 C4 EC 89 A0 | 0x103A4D60 (PD+0x3A4D60) |
| +0x560FB | 0x6FB060FB | E8 20 FA FF FF | 0x6FB05B20 (D2Client+0x55B20) |

All four installed targets agree with predictions. This is live instruction inspection, not execution tracing of all four paths.

| ProjectDiablo pointer RVA | Captured value | Interpretation |
|---|---|---|
| +0x5E0974 | 0x6FB04280 | D2Client+0x54280, matches damage delegate prediction |
| +0x5E09B4 | 0x6FB04E10 | D2Client+0x54E10, matches property delegate prediction |
| +0x5EAC28 | 0x00000000 | Special-property delegate not initialized at capture |
| +0x5EA26C | 0x00000000 | Special aggregate delegate not initialized at capture |

Reinspection of baseline confirms explicit lazy resolution at PD+0x31EF60 and +0x31EF90: compare cached pointer against zero, call resolver if zero, store EAX at +0x31EF7D / +0x31EFAD, then jump indirectly through cached slot at +0x31EF83 / +0x31EFB3. Zero at capture is not a hook failure; it also does not establish a resolved target. Static candidate targets remain D2Client+0x54880 and +0x54780 respectively. The first special path is selected if the query called at PD+0x2B47E8 returns 0xB; the second at +0x2B493F is guarded by [EBP+0x18] != 0, a nonzero result from the +0x309C60 call with selector 0x39, and zero result from +0x307F70 with selector 0x7A. Semantic trigger not yet established; no forced branch/register edits.

Remaining runtime evidence: actual destination pointer/capacity on executed forwarding calls (static traced owner size 512 WCHAR), lazy delegate targets if naturally exercised. Do not require another crash or force special branches. The special/native paths must be included in patch coverage even if rare. Worst-case line lengths and full downstream consumer coverage remain unresolved. No native or BH source modifications made during this capture.
