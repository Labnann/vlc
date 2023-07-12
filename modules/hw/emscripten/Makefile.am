emscriptendir = $(pluginsdir)/emscripten

if !HAVE_EMSCRIPTEN
libglconverter_emscripten_plugin_la_SOURCES = hw/emscripten/converter.cpp video_output/emscripten/common.cpp
libglconverter_emscripten_plugin_la_CPPFLAGS = $(AM_CPPFLAGS)
libglconverter_emscripten_plugin_la_CXXFLAGS = $(AM_CXXFLAGS)
libglconverter_emscripten_plugin_la_LIBADD = $(AM_LIBADD) 
endif

if HAVE_EMSCRIPTEN
if !HAVE_DYNAMIC_PLUGINS
libglconverter_emscripten_plugin_la_SOURCES = hw/emscripten/converter.cpp video_output/emscripten/common.cpp
libglconverter_emscripten_plugin_la_CPPFLAGS = $(AM_CPPFLAGS)
libglconverter_emscripten_plugin_la_CXXFLAGS = $(AM_CXXFLAGS)
libglconverter_emscripten_plugin_la_LIBADD = $(AM_LIBADD)
emscripten_LTLIBRARIES = libglconverter_emscripten_plugin.la
endif
endif
