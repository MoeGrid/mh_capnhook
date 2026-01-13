project('minhook', 'c')

add_project_arguments(
    '-DWIN32_LEAN_AND_MEAN',
    language: 'c',
)

if meson.get_compiler('c').get_argument_syntax() != 'msvc'
    add_project_arguments(
        '-ffunction-sections',
        '-fdata-sections',
        '-masm=intel',
        language: 'c',
    )

    add_project_link_arguments(
        '-Wl,--gc-sections',
        '-static-libgcc',
        language: 'c',
    )
endif

minhook_lib = static_library(
    'minhook',
    include_directories: include_directories('include', 'src'),
    sources: [
        'src/buffer.c',
        'src/hook.c',
        'src/trampoline.c',
        'src/hde/hde32.c',
        'src/hde/hde64.c',
    ],
)

minhook_dep = declare_dependency(
    link_with: minhook_lib,
    include_directories: include_directories('include'),
)
