# sp

stb-style collection of single-header C libraries

> [!WARNING]
> This project is not in production ready state yet. API is subject to change.

## Installation

I lied, by default single-header libs are not actually "single" or self-contained, they may include one or more sp_* headers to decrease duplicate code and development complexity. The table below lists all libraries and their dependencies:

| library                        | description                       | depends on                                             |
| ------------------------------ | --------------------------------- | ------------------------------------------------------ |
| **[sp.h](sp.h)**               | all headers bundled in one file   | all                                                    |
| **[sp_utils.h](sp_utils.h)**   | utility functions and macro       | none                                                   |
| **[sp_arena.h](sp_arena.h)**   | arena allocator with mmap backend | [sp_utils.h](sp_utils.h)                               |
| **[sp_buffer.h](sp_buffer.h)** | bytes buffer                      | [sp_utils.h](sp_utils.h)                               |
| **[sp_string.h](sp_string.h)** | string functions                  | [sp_buffer.h](sp_buffer.h)<br>[sp_utils.h](sp_utils.h) |

So, you have three options to make it compile and link properly:

1. Download the header you need and all its dependencies, put them in the same directory. It is suitable for cases when you find them all useful to include in your project.
2. Clone the repo and build self-contained files. This will create `dist` directory with real single-header libs that you can use as is:

```bash
git clone https://github.com/shadowy-pycoder/sp.git
cd sp
make dist
```

3. Download archive from [Releases](https://github.com/shadowy-pycoder/sp/releases) page. The downside is it may be outdated or absent.

## Usage

```c
#define SP_ARENA_IMPLEMENTATION
#define SP_ARENA_NOSTRIP_PREFIX // keep prefix for arena functions
#include "sp_arena.h"

int main(void) {
    SP_Arena *arena = sp_arena_create(MiB(5), MiB(1));
    if (arena == NULL) return 1;
    sp_arena_destroy(arena);
    return 0;
}
```

See documentation for more info:

```bash
git clone https://github.com/shadowy-pycoder/sp.git
cd sp
make docs
xdg-open docs/html/index.html
```

## TODO

- [ ] Make it cross-platform
- [ ] Add C++ compilers support

## Contributing

Are you a developer?

- Fork the repository
- Create your feature branch: `git switch -c my-new-feature`
- Add your changes
- Add tests and make sure they pass
- Commit your changes: `git commit -am 'Add some feature'`
- Push to the branch: `git push origin my-new-feature`
- Submit a pull request

## License

MIT
