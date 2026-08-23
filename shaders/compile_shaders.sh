~/.sdk/slang/bin/slangc post_process.slang -target spirv -profile spirv_1_4 -emit-spirv-directly -fvk-use-entrypoint-name -entry vert_main -entry frag_main -o post_process.spv
spirv-opt --strip-debug post_process.spv -o post_process.spv
cp post_process.spv ../build/post_process.spv
