project(
  'cactus',
  'c',
  version: '0.1.0',
  default_options: ['c_std=c17', 'warning_level=3'],
)

sqlite = dependency('sqlite3')

executable(
  'cactus',
  files('src/main.c'),
  dependencies: [sqlite],
  install: true,
)
