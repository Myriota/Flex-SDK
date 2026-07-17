project('libflex',
  'c',
  version: '1.8.0',
  meson_version: '>=0.61.2'
)

flex_options_c = configure_file(
  input: 'config/flex_options.c.in',
  output: 'flex_options.c',
  configuration : {
    'skip_gnss' : get_option('skip_gnss').to_string(),
    'disable_ble_adv' : get_option('disable_ble_adv').to_string(),
    'rssi_calc_support' : get_option('rssi_calc_support').to_string(),
    'flex_sdk_version' : '2.6.1',
  },
)

ldscript = '@0@/ldscripts/APP.ld'.format(meson.current_source_dir())
ldscript_args = '-T@0@'.format(ldscript)
fs = import('fs')
if not fs.exists(ldscript)
  error('Missing linker script: "@0@". Maybe you deleted it?'.format(ldscript))
endif

system_image_version = '2.2.0-FlexSense'
system_image = '@0@/system_image/system_image-@1@.bin'.format(meson.current_source_dir(), system_image_version)
libflex = '@0@/lib/libflex-v@1@.a'.format(meson.current_source_dir(), meson.project_version())
foreach file: [system_image, libflex]
  if not fs.exists(file)
    error('Missing "@0@". Please run `python scripts/download_binaries.py` to download it.'.format(file))
  endif
endforeach

includes = include_directories('include')
libflex_dep = declare_dependency(
    sources: [
        flex_options_c,
    ],
    include_directories: includes,
    link_args: [
      ldscript_args,
      '-Wl,--whole-archive',
      libflex,
      '-Wl,--no-whole-archive',
    ],
)
