project('voxcpm_2026', 'c', version : '2.0.3', default_options : ['c_std=c11', 'warning_level=3'])

c = meson.get_compiler('c')
deps = [dependency('dl')]

executable('voxcpm_2026', 'bin/main.c', 'src/options.c', dependencies : deps, install : true)
