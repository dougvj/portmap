project('portmap', 'c',
  version : '0.1',
  default_options : ['warning_level=3'])

cc = meson.get_compiler('c')

exe = executable('portmap', 'portmap.c',
  install : true, dependencies: [dependency('json-c'), cc.find_library('bsd')])

test('basic', exe)
