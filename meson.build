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
  thread_args = []
  if host_machine.system() == 'darwin'
    cpp = meson.get_compiler('cpp')
    probe = '''#include <thread>
  #include <stop_token>
  int main() { std::jthread worker([](std::stop_token) {}); }'''
    if not cpp.links(probe, args: ['-std=c++20'], name: 'C++20 cancellation')
      if not cpp.links(probe, args: ['-std=c++20', '-fexperimental-library'], name: 'libc++ experimental cancellation')
        error('C++20 jthread and stop_token support is required')
      endif
      thread_args = ['-fexperimental-library']
    endif
  endif
  pshon_net_http_dep = declare_dependency(compile_args: thread_args, link_args: thread_args,
    dependencies: [pshon_net_dep, dependency('libcurl', version: '>=7.85'), dependency('threads')])
  meson.override_dependency('pshon-net-http', pshon_net_http_dep)
  if not get_option('tests').disable_auto_if(meson.is_subproject()).disabled()
    check = executable('http_test', 'tests/http.cpp', dependencies: pshon_net_http_dep)
    test('loopback', find_program('python3'), args: [files('tests/server.py'), check])
  endif
endif
