project(
  'cactus',
  'c',
  version: '0.1.0',
  default_options: ['c_std=c23', 'warning_level=3'],
)

add_project_arguments('-D_POSIX_C_SOURCE=200809L', language: 'c')

sqlite = dependency('sqlite3')

executable(
  'cactus',
  files('src/main.c', 'src/utils/paths.c', 'src/history/sources.c', 'src/history/io.c'),
  include_directories: include_directories('src'),
  dependencies: [sqlite],
  install: true,
)
