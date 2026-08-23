~/.sdk/slang/bin/slangc sprite_pixel.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vert_main -entry frag_main -o sprite_pixel.spv
spirv-opt --strip-debug sprite_pixel.spv -o sprite_pixel.spv
cp sprite_pixel.spv ../build/sprite_pixel.spv
