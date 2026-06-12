~/.sdk/slang/bin/slangc sprite_pixel.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -entry fragMain -o sprite_pixel.spv
spirv-opt --strip-debug sprite_pixel.spv -o sprite_pixel.spv
cp sprite_pixel.spv ../build/sprite_pixel.spv
~/.sdk/slang/bin/slangc sprite_standard.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -entry fragMain -o sprite_standard.spv
spirv-opt --strip-debug sprite_standard.spv -o sprite_standard.spv
cp sprite_standard.spv ../build/sprite_standard.spv
