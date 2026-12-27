# Keep size_t (money, inventory, cumulative totals) 64-bit in the C++ code.
# Binaryen lowers the result to wasm32 for browsers without memory64.
target_compile_options(bookstore_core PUBLIC -sMEMORY64=2 -fexceptions)
target_link_options(bookstore_core INTERFACE -sMEMORY64=2 -fexceptions)

add_executable(bookstore_wasm bridge.cpp)
target_link_libraries(bookstore_wasm PRIVATE bookstore_core)
target_link_options(bookstore_wasm PRIVATE
    -g0
    --no-entry
    -sMODULARIZE=1
    -sEXPORT_ES6=1
    -sENVIRONMENT=web
    -sALLOW_MEMORY_GROWTH=1
    -sSTACK_SIZE=1048576
    -sDYNAMIC_EXECUTION=0
    -sEXPORTED_FUNCTIONS=_bookstore_command
    -sEXPORTED_RUNTIME_METHODS=FS,IDBFS,cwrap
    -lidbfs.js
)
