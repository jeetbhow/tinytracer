project(
    'tinytracer', 'cpp',
    version : '0.1',
    default_options : ['warning_level=3', 'cpp_std=c++23', 'buildtype=release', 'b_lto=true']
)

inc_dir = include_directories('include')

subdir('src')

executable(
    'tinytracer', 
    'main.cpp', 
    include_directories: inc_dir,
    dependencies: tinytracer_dep
)

subdir('tests')
