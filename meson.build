project(
    'nano-engine', 
    'cpp',
    version: '0.1',
    default_options: ['cpp_std=c++20', 'optimization=2']
)

cc = meson.get_compiler('cpp')
sources = ['src/main.cpp']
includes = include_directories('inc')
dependencies = [cc.find_library('raylib', required: true)]

if host_machine.system() == 'linux'
  dependencies += [
    cc.find_library('gl', required: true),
    cc.find_library('m'),
    cc.find_library('pthread'),
    cc.find_library('dl'),
    cc.find_library('rt'),
    cc.find_library('X11')
  ]
elif host_machine.system() == 'darwin'
  dependencies += [
    cc.find_library('raylib', dirs: ['/opt/homebrew/lib']), # fallback
    cc.find_library('OpenGL'),
    cc.find_library('Cocoa'),
    cc.find_library('IOKit'),
  ]
elif host_machine.system() == 'windows'
  dependencies += [
    cc.find_library('opengl32'),
    cc.find_library('gdi32'),
    cc.find_library('winmm')
  ]
endif

static_library(
    'engine', 
    sources,
    include_directories: includes,
    dependencies: dependencies
)