gtest_dep = dependency('gtest_main', fallback: ['gtest', 'gtest_main_dep'])

unit_tests = executable(
    'tinytracer_tests',
    dependencies: [tinytracer_dep, gtest_dep],
)

test('unit', unit_tests)
