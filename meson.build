project(
    'tinytracer', 'cpp',
    version : '0.1',
    default_options : ['warning_level=3', 'cpp_std=c++14']
)

inc_dir = include_directories('include')

subdir('src')

exe = executable(
    'tinytracer', 
    'main.cpp', 
    include_directories: inc_dir,
    dependencies: tinytracer_dep
)

test('basic', exe)

subdir('tests')
