project('pshon-net', 'cpp', version : '1.0.0', meson_version : '>=1.3', default_options : ['cpp_std=c++20', 'warning_level=3'])
inc = include_directories('include')
lib = static_library('pshon_net', 'src/body.cpp', include_directories : inc)
pshon_net_dep = declare_dependency(link_with : lib, include_directories : inc)
meson.override_dependency('pshon-net', pshon_net_dep)
if not get_option('tests').disable_auto_if(meson.is_subproject()).disabled()
  dt = dependency('doctest', fallback : ['doctest', 'doctest_dep'])
  test('body', executable('body_tests', 'tests/body.cpp', dependencies : [dt, pshon_net_dep]))
endif

if get_option('http')
  pshon_net_http_dep = declare_dependency(dependencies: [pshon_net_dep, dependency('libcurl', version: '>=7.85'), dependency('threads')])
  meson.override_dependency('pshon-net-http', pshon_net_http_dep)
  if not get_option('tests').disable_auto_if(meson.is_subproject()).disabled()
    check = executable('http_test', 'tests/http.cpp', dependencies: pshon_net_http_dep)
    test('loopback', find_program('python3'), args: [files('tests/server.py'), check])
  endif
endif
