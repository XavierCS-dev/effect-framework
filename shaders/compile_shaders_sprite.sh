~/.sdk/slang/bin/slangc post_process.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -entry fragMain -o post_process.spv
spirv-opt --strip-debug post_process.spv -o post_process.spv
cp post_process.spv ../build/post_process.spv
~/.sdk/slang/bin/slangc sprite_vert.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -o sprite_vert.spv
spirv-opt --strip-debug sprite_vert.spv -o sprite_vert.spv
cp sprite_vert.spv ../build/sprite_vert.spv
~/.sdk/slang/bin/slangc sprite_frag.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry fragMain -o sprite_frag.spv
spirv-opt --strip-debug sprite_frag.spv -o sprite_frag.spv
cp sprite_frag.spv ../build/sprite_frag.spv
~/.sdk/slang/bin/slangc sprite_vert_pixel.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -o sprite_vert_pixel.spv
spirv-opt --strip-debug sprite_vert_pixel.spv -o sprite_vert_pixel.spv
cp sprite_vert_pixel.spv ../build/sprite_vert_pixel.spv
