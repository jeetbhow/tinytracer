tinytracer_lib = library(
    'tinytracer_lib',
    'vec3.cpp',
    'ray.cpp',
    'sphere.cpp',
    'camera.cpp',
    'image.cpp',
    include_directories: inc_dir,
)

tinytracer_dep = declare_dependency(
    link_with: tinytracer_lib,
    include_directories: inc_dir
)
