tinytracer_lib = static_library(
    'tinytracer_lib',
    'vec3.cpp',
    'ray.cpp',
    'material.cpp',
    'object.cpp',
    'scene.cpp',
    'camera.cpp',
    'image.cpp',
    'renderer.cpp',
    include_directories: inc_dir,
)

tinytracer_dep = declare_dependency(
    link_with: tinytracer_lib,
    include_directories: inc_dir
)
