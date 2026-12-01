#![allow(dead_code)]

/// All signed integers appearing anywhere in `s`.
pub fn ints(s: &str) -> Vec<i64> {
    let mut out = Vec::new();
    let b = s.as_bytes();
    let mut i = 0;
    while i < b.len() {
        let neg = b[i] == b'-' && i + 1 < b.len() && b[i + 1].is_ascii_digit();
        if b[i].is_ascii_digit() || neg {
            let start = i;
            i += 1;
            while i < b.len() && b[i].is_ascii_digit() {
                i += 1;
            }
            out.push(s[start..i].parse().unwrap());
        } else {
            i += 1;
        }
    }
    out
}

/// Input as a grid of bytes, one row per line.
pub fn grid(s: &str) -> Vec<Vec<u8>> {
    s.lines().map(|l| l.bytes().collect()).collect()
}
