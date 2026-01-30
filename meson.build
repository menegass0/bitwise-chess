project('bitwise_chess', 'c')

gtk = dependency('gtk4')

# install_data(
#   'style.css',
#   install_dir: get_option('datadir') / 'bitwise_chess'
# )

sources = [
  'main.c',
  'style.c',
  'piece.c',
  'state.c'
]


executable(
  'bitwise_chess',
  sources,
  dependencies: gtk
)

