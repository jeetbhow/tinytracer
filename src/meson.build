tinytracer_lib = static_library(
    'tinytracer_lib',
    'geometry/vec3.cpp',
    'geometry/ray.cpp',
    'material.cpp',
    'geometry/hit_record.cpp',
    'geometry/sphere.cpp',
    'geometry/circle.cpp',
    'geometry/plane.cpp',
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
