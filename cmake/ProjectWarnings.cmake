add_library(project_warnings INTERFACE)

# Enable warnings early and aggressively
target_compile_options(project_warnings
    INTERFACE

        # ======================
        # GCC & Clang (common)
        # ======================
        $<$<CXX_COMPILER_ID:GNU,Clang>:
            -Wall
            -Wextra
            -Wshadow
            -Wnon-virtual-dtor
            -Wold-style-cast
            -Wcast-align
            -Wunused
            -Woverloaded-virtual
            -Wpedantic
            -Wconversion
            -Wsign-conversion
            -Wdouble-promotion
            -Wformat=2
        >

        # ======================
        # GCC-only warnings
        # ======================
        $<$<CXX_COMPILER_ID:GNU>:
            -Wlogical-op
            -Wnull-dereference
            -Wuseless-cast
            -Wduplicated-cond
            -Wduplicated-branches
            -Wmisleading-indentation
            -Wimplicit-fallthrough
        >

        # ======================
        # Clang-only warnings
        # ======================
        $<$<CXX_COMPILER_ID:Clang>:
            -Wimplicit-fallthrough
        >

        # ======================
        # MSVC
        # ======================
        $<$<CXX_COMPILER_ID:MSVC>:
            /W4
            /permissive-
            /w14242
            /w14254
            /w14263
            /w14265
            /w14287
            /we4289
            /w14296
            /w14311
            /w14545
            /w14546
            /w14547
            /w14549
            /w14555
            /w14619
            /w14640
            /w14826
            /w14905
            /w14906
            /w14928
        >
)

option(ENABLE_WERROR "Treat warnings as errors" OFF)

if (ENABLE_WERROR)
    target_compile_options(project_warnings
        INTERFACE
            $<$<CXX_COMPILER_ID:GNU,Clang>:-Werror>
            $<$<CXX_COMPILER_ID:MSVC>:/WX>
    )
endif()
