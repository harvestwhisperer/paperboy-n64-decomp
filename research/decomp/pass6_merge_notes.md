# Pass 6 merge notes: what each worker reported and what each merge reconciled

## A (efef787): tu_F5C80, 60/60 matched
- Renames applied at merge: func_8012D950 -> __12Unk_801299F0, func_8012DA28 -> _._12Unk_801299F0,
  D_801299F0 -> _vt.12Unk_801299F0; the .set alias block dropped.
- Stand-ins for B's classes (B's headers win at B's merge; keep the methods A calls):
  unk_801296E8.h (tu_F5430 base), unk_8012D934.h (effect), unk_80129AF0/80129B60 (F9800),
  unk_80129BC8 (FA220), unk_80129C10 (FA860), unk_80129C98 (FAC90), unk_80129D10 (FB4B0),
  unk_80129D60 (FB9B0), unk_80129DA0 (FBD10), unk_80129ED0 (FD0A0), unk_801346BC (FC500; its
  destructor func_80134678 is reached through a `.set _._12Unk_801346BC` alias in tu_F5C80).
- Signatures changed: Unk_80024F30::vfunc8 and Unk_80002AC8::vfunc8 ->
  `void (GolRenderDevice*, const char* path, s32 binary)`.
- unk_800B1C40.h: the forward declaration Unk_8012D950 -> Unk_801299F0, `player` typed with it.
- tu_88A80 vfunc5: draw calls are Unk_801299F0 methods (W1's also item touches the same TU).
- tu_10A650.h (W1's): class Unk_80142D84 forward, func_80142928/9AC/A30 declared.
- Open: GolApp::unk78 is a GolRenderDevice* (still s32; tu_88A80 casts).
