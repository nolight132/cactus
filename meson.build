project(
  'cactus',
  'c',
  version: '0.1.0',
  default_options: ['c_std=c23', 'warning_level=3'],
)

add_project_arguments('-D_POSIX_C_SOURCE=200809L', language: 'c')

sqlite = dependency('sqlite3')

cactus_lib = static_library(
  'cactus',
  files('src/utils/paths.c', 'src/history/sources.c', 'src/history/io.c'),
  include_directories: include_directories('src'),
  dependencies: [sqlite],
)

cactus_dep = declare_dependency(
  link_with: cactus_lib,
  include_directories: include_directories('src'),
  dependencies: [sqlite],
)

executable(
  'cactus',
  files('src/main.c'),
  dependencies: [cactus_dep],
  install: true,
)

paths_exe = executable(
  'paths_test',
  files('tests/paths_test.c'),
  dependencies: [cactus_dep],
)

foreach case : [
  'home_from_env',
  'home_ignores_relative',
  'join_root',
  'absolute',
  'exists_checks',
  'join_existing_found',
  'join_existing_missing',
]
  test('paths/' + case, paths_exe, args: [case])
endforeach

io_exe = executable(
  'io_test',
  files('tests/io_test.c'),
  dependencies: [cactus_dep],
)

foreach case : ['read_file_happy', 'read_file_not_found']
  test('io/' + case, io_exe, args: [case])
endforeach
