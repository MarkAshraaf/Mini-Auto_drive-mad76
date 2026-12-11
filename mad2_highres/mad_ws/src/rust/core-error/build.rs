extern crate version_check;

fn main() {
    match version_check::Version::read() {
        Some(d) => for i in 0..65536 {
            if d.at_least(&format!("1.{}.0", i)) {
                println!("cargo:rustc-cfg=rustc_1_{}_0", i)
            } else {
                break;
            }
        },
        None => println!("Failed to read the version.")
    };
}