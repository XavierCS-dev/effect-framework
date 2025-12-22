~/.sdk/slang/bin/slangc post_process.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -entry fragMain -o post_process.spv
spirv-opt --strip-debug post_process.spv -o post_process.spv
cp post_process.spv ../../build/post_process.spv
~/.sdk/slang/bin/slangc triangle.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -o triangle.spv
spirv-opt --strip-debug triangle.spv -o triangle.spv
cp triangle.spv ../../build/triangle.spv
~/.sdk/slang/bin/slangc triangle_frag.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry fragMain -o triangle_frag.spv
spirv-opt --strip-debug triangle_frag.spv -o triangle_frag.spv
cp triangle_frag.spv ../../build/triangle_frag.spv
