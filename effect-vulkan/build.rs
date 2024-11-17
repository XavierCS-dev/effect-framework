use cmake::Config;
use std::env;
use std::path::PathBuf;

fn main() {
    let out = Config::new("effect-renderer").build();
    println!("cargo:rustc-link-search={}/include", out.display());
    println!("cargo:rustc-link-lib=static=EffectRendererLib");

    let bindings = bindgen::Builder::default()
        .header("effect-renderer/include/main.h")
        .parse_callbacks(Box::new(bindgen::CargoCallbacks::new()))
        .generate()
        .expect("Unable to generate bindings");

    let out_path = PathBuf::from(env::var("OUT_DIR").unwrap());

    bindings
        .write_to_file(out_path.join("bindings.rs"))
        .expect("Couldn't write bindings!");
}
