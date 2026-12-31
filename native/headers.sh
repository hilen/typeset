set -eu
mkdir -p target/headers
cd target/headers
touch ctype.h inttypes.h assert.h cassert cfloat climits cmath cstdarg cstddef cstdio cstdlib cstring cerrno stdio.h stdlib.h string.h math.h locale.h atomic algorithm memory functional utility limits type_traits initializer_list new mutex
mkdir -p ../c-headers
cd ../c-headers
touch stdatomic.h stdbool.h stdint.h stddef.h limits.h
