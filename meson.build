project('capnhook', 'c', version: '0.2.2')

add_project_arguments(
    '-DCOBJMACROS',
    '-DWIN32_LEAN_AND_MEAN',
    language: 'c',
)

if meson.get_compiler('c').get_argument_syntax() != 'msvc'
    add_project_arguments(
        '-ffunction-sections',
        '-fdata-sections',
        language: 'c',
    )

    add_project_link_arguments(
        '-Wl,--gc-sections',
        '-static-libgcc',
        language: 'c',
    )
endif

inc = include_directories('.')

minhook_lib = static_library(
    'minhook',
    include_directories: include_directories('minhook/include', 'minhook/src'),
    sources: [
        'minhook/src/buffer.c',
        'minhook/src/hook.c',
        'minhook/src/trampoline.c',
        'minhook/src/hde/hde32.c',
        'minhook/src/hde/hde64.c',
    ],
)

minhook_dep = declare_dependency(
    link_with: minhook_lib,
    include_directories: include_directories('minhook/include'),
)

subdir('hook')
subdir('hooklib')
subdir('inject')
