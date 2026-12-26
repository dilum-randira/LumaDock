// Modified for LumaDock on 2026-12-26. See NOTICE.md.
//! Gives the program its icon, its manifest and what Explorer says about it.
fn main() {
    println!("cargo:rerun-if-changed=res");
    let mut r = winresource::WindowsResource::new();
    r.set_icon("res/smooth.ico").set_manifest_file("res/smooth.manifest").set("ProductName", "LumaDock").set("FileDescription", "LumaDock").set("LegalCopyright", "Smooth contributors and LumaDock contributors, GPL-3.0");
    if let Err(e) = r.compile() {
        // The program works without it, for those who build without the resource compiler.
        println!("cargo:warning=no icon: {e}");
    }
}
