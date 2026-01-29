project('bitwise_chess', 'c')

gtk = dependency('gtk4')

# install_data(
#   'style.css',
#   install_dir: get_option('datadir') / 'bitwise_chess'
# )

executable(
  'bitwise_chess',
  ['main.c', 'style.c'],
  dependencies: gtk
)