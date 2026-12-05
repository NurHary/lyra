```
Version=0.0.1
Do Not Use
```

# Lyra Multi Purpose C Library

Custom Multi Purpose C Library Used by KillingWhales / myself, written
in pure C with support for C99 without any dependencies except for
libc.  Lyra is mixed single header paradigm and traditional library.

# Libraries
Modules Name|  Description  |LatestVersion
:------------|:-----------:|-----------------:
lystring   | String data types | 0.01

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
Macros Config | Description | Used On  | Examples
:---------------|-------------|:---------|:-----------
LYC_USEARENA | Use Arena for every allocation, this affect every function implementation adding aditional parameter for pointer to arena | lystr, lycontainer | ```#define LYC_USEARENA```
LYC_DEFAULTARENA | Use default lyra arena | lystr, lycontainer |``` #define LYC_DEFAULTARENA "path/to/lyarena.h"```
LYC_CUSTOMARENA | Use Custom Arena, You also must define arena datatype and the free and construct of the arena | lystr, lycontainer | ```#define LYC_CUSTOMARENA "path/to/include/header/of/arena"```
LYC_CUSTOMARENAALLOC | Custom Arena Allocation Function | lystr, lycontainer | ```#define function of arena```
LYC_CUSTOMARENAFREE | Custom Arena Free Function |  lystr, lycontainer | ```#define LYC_CUSTOMARENAFREE```
LYC_CUSTOMARENATYPE | Custom Arena data types / struct | lystr, lycontainer | ```#define LYC_CUSTOMARENATYPE type```
</details>

<details>
<summary>Conding Convetions</summary>
## Coding Conventions
- Function to create struct or freeing it will be written as snake_case while
function who work around struct use camelCase
- Macros Config always have "LYC_" prefix
</details>
