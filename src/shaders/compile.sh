~/.sdk/slang/bin/slangc post_process.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -entry fragMain -o post_process.spv
spirv-opt --trim-capabilities --strip-debug post_process.spv -o post_process.spv
cp post_process.spv ../../build/post_process.spv
~/.sdk/slang/bin/slangc triangle.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vertMain -entry fragMain -o triangle.spv
spirv-opt --trim-capabilities --strip-debug triangle.spv -o triangle.spv
cp triangle.spv ../../build/triangle.spv
