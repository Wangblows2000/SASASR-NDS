# Naming conventions

A name states what the ROM proves. If the purpose is not known, the symbol keeps its default
name (`func_ADDR`, `data_ADDR`) or carries an `_unk_` marker. Never guess to fill a gap.

## Functions

| Kind | Form | Example |
|---|---|---|
| Method of an identified class | `Class_VerbNoun` | `Racer_UpdateDrift` |
| Method, class known, purpose not | `Class_unk_ADDR` | `Racer_unk_020131a4` |
| Constructor, destructor, deleting destructor | `Class_ctor`, `Class_dtor`, `Class_deletingDtor` | |
| Free function of a system | `System_VerbNoun` | `SaveData_Load` |
| Accessor | `Class_GetX`, `Class_SetX`, `Class_IsX` | |
| Library function (Nitro SDK, NitroSystem, DWC, GameSpy, MSL, compiler runtime) | its official name | `OS_DisableInterrupts` |
| Official name used by more than one file-static | `<Official>_<file stem>` | `AlarmCallback_stream` |

Overloads or several constructors take a descriptive suffix (`Vec_ctorXYZ`), not a number.
Library names follow the library's own style, including its case and underscores.

## Data

| Kind | Form |
|---|---|
| Global variable | `gName` |
| Variable used by one source file | `sName` |
| Constant table | `kName` |
| Virtual table | `Class_vtable` |
| Library data | the official name if known, else `sName_<file>` |
| String literal | not named; it becomes a literal when its file owns the data |

## Types, fields and locals

- Classes and structs are PascalCase, with no address in the name. Fields are camelCase.
- An unknown field is `unk_OFFSET` (hex, no `0x`), unknown padding is `pad_OFFSET`.
- Enum types are PascalCase and values are `TYPE_VALUE` in capitals. Macros are capitals.
- Booleans read as a statement: `isActive`, `hasShield`.
- Parameters and locals are camelCase and named after their role (`racer`, `dt`), not their register.
- A method written as a C function takes its object as `self`.
- Fixed-point values use `fx32`/`fx16`. State the unit in a comment when it is known.

## Evidence

Every named symbol has an entry in `config/eur/symbol_evidence.yaml` starting with one word:

- `confirmed`: a string, a byte-identical library function, or behaviour with only one reading.
- `strong`: several independent signs agree.
- `tentative`: the best reading, not proven. The evidence text must say what is missing.

Not evidence: an earlier guess, a name that "sounds right", or a struct field somebody else named
without evidence. A wrong name is worse than a default name.
