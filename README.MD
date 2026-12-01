# vkvgpp

Simple and quick C++14 wrapper for [vkvg](https://jpbruyere.github.io/vkvg/).

## Dependencies

- [vkvg](https://github.com/jpbruyere/vkvg) - Vulkan Vector Graphics - the library being wrapped
- Vulkan library - used for the example
- V compiler - optional, used only for build preseting

> [!NOTE]
> Does not include `vkvg-svg`, might be in the future

## How to use

### Using FetchContent

Add this to one of your CMakeLists.txt

```CMake
include(FetchContent)
FetchContent_Declare(
	vkvgpp
	GIT_REPOSITORY https://github.com/PSWGameWorkID/vkvgpp
	GIT_TAG 6fab0a402ec22a974a968869baf0f9ba384c9121 # Dec 01, 2026
)
FetchContent_MakeAvailable(vkvgpp)
# ...
target_link_library(my_app PRIVATE vkvgpp) # transitively links to vkvg too
```

> **Don't forget to replace the Git tag** to whichever commit you'd like to pin to,
> you can also use branch name, or just not using any and always use the latest
> code from the main branch (not recommended because Git repo main branches changes
> over time ).

### Classic Compile and Install

```bash
git clone https://github.com/PSWGameWorkID/vkvgpp
cd vkvgpp
cmake -S . -B .build -DCMAKE_BUILD_TYPE=MinSizeRel -GNinja
cmake --build .build
cmake --install .build --prefix .install
# The built library located in the .install/ directory
```

### Options

> You can use all of vkvg's CMake options during build if you enable the
> `VKVGPP_FETCH_VKVG_GIT`.

- `VKVGPP_FETCH_VKVG_GIT` (boolean) - Fetch vkvg separately instead of using system-installed vkvg library,
  Enabled by default
- `VKVGPP_BUILD_EXAMPLES` (boolean) - Build example code, compiler must support C++20, disabled by default
- `VKVGPP_FETCH_VKVG_GIT_TAG` (string) - Which vkvg repo tag to fetch, by default uses the commit that was
  authored in Oct 26, 2026 of main branch (might be updated accordingly)

### Example

You can check the `example` directory for how to use the library.

## Regarding LLM

### Usage Disclosure

This project **does not use** any LLM to assist development in any way.

### LLM Training

This project follows upstream vkvg's stance on LLM Training.

## Contributing

Issue reports are welcome, Pull Requests containing bugfixes when for this wrapper
are welcome too.

## License

MIT License, see [LICENSE](LICENSE)
