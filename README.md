```
Version=0.01
Do Not Use
```

# Lyra Multi Purpose C Library

Custom Multi Purpose C Library Used by KillingWhales / myself, written
in pure C with support for C99 without any dependencies except for
libc.  Lyra is mixed single header paradigm and traditional library.

# Libraries
Modules Name|  Description  |LatestVersion | Last Updated
:-----------|:-----------:|-----------------:|:---------
lystr   | Null Terminated with len based string implementation | 0.02 | 05-12-2026
lycon.h | Conditional Compile Renaming | 0.02 | 05-12-2026

<details>
<summary>Macros Flag</summary>

## Main Macros Flag
The most used
- LYCONFIG="<config header>": enables global configuration of lyra, more explained on section Macros Config
- NDEBUG : No Debug / disable debug info
</details>

<details>
<summary>Macros Config</summary>

## Macros Config
macros config almost differ from each modules, but they all share the same pattern:
- ```LY<MODULES>C_<CONFIG>```: for spesific modules configuration
- ```LYC_<CONFIG>```: for global modules configuration

You can uses Macros Config by defining config header files using ```LYCONFIG``` name when compiling with the value of header config path.

for instances:
```gcc -o main -DLYCONFIG='"conf.h"' main.c function.c```

### List of macros Config
#### Global
Macros Config | Description | Used On  | Values Criteria | Examples
:-------------|-------------|:---------|:--------------- | :-----------
**LYC_USEARENA** | Use Arena for every allocation, this affect every function implementation adding aditional parameter for pointer to arena | lystr, lycontainer | **NONE** | ```#define LYC_USEARENA```
**LYC_DEFAULTARENA** | Use default lyra arena, you don't have to add this if lyarena.h is in the same drectories as other modules | lystr, lycontainer | **path to lyarena.h** |``` #define LYC_DEFAULTARENA "path/to/lyarena.h"```
**LYC_CUSTOMARENA** | Use Custom Arena, You also must define arena datatype and the free and construct of the arena | lystr, lycontainer | **path to custom arena header** | ```#define LYC_CUSTOMARENA "path/to/include/header/of/arena"```
LYC_CUSTOMARENAALLOC | Custom Arena Allocation Function | lystr, lycontainer | **function that copy the value of (data) with it (size) and return void pointer**; ```void* arenaalloc(void* data, size_t size)``` | ```#define LYC_CUSTOMARENAALLOC customarena_push```
LYC_CUSTOMARENAFREE | Custom Arena Free Function |  lystr, lycontainer | **Function that only takes pointer to (data), implementation may vary** ```void arenafree(void* data)```|  ```#define LYC_CUSTOMARENAFREE customarena_free```
LYC_CUSTOMARENATYPE | Custom Arena data types / struct | lystr, lycontainer | **Any Arena Type. it will instantly work if the arena have the same field as lyarena, otherwise it will need readjustment** | ```#define LYC_CUSTOMARENATYPE type```

<!-- //~ TODO(KillingWhales): ARENA ADJUSTMENT -->

#### lystrings
Macros Config | Description | Used On  | Values Criteria | Examples
:-------------|-------------|:---------|:--------------- | :-----------


</details>

<details>
<summary>Conding Convetions</summary>

## Coding Conventions
- Function to create struct, freeing it, and access data from struct will be written as snake_case while
function who work around struct use camelCase
- Macros Config always have "LY..C_" prefix
</details>
