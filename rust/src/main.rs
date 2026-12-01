mod days;
mod util;

use std::path::PathBuf;
use std::time::Instant;

fn input_path(day: u32, part: u32) -> PathBuf {
    let dir = PathBuf::from(env!("CARGO_MANIFEST_DIR")).join("../inputs");
    let specific = dir.join(format!("day{day}_problem{part}.txt"));
    if specific.exists() {
        specific
    } else {
        // Part 2 usually shares part 1's input.
        dir.join(format!("day{day}_problem1.txt"))
    }
}

fn run(day: u32, part: u32, override_path: Option<&str>) {
    let (p1, p2) = days::get(day).unwrap_or_else(|| panic!("day {day} not registered"));
    let solver = if part == 1 { p1 } else { p2 };
    let path = override_path
        .map(PathBuf::from)
        .unwrap_or_else(|| input_path(day, part));
    let input = std::fs::read_to_string(&path)
        .unwrap_or_else(|e| panic!("can't read {}: {e}", path.display()));
    let start = Instant::now();
    let answer = solver(&input);
    println!("day {day} part {part}: {answer}  ({:.2?})", start.elapsed());
}

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    let usage = "usage: aoc2026 <day> [part] [input-file]";
    let day: u32 = args.first().and_then(|s| s.parse().ok()).expect(usage);
    let part: Option<u32> = args.get(1).and_then(|s| s.parse().ok());
    let path = args.get(2).map(String::as_str);
    match part {
        Some(p @ (1 | 2)) => run(day, p, path),
        Some(_) => panic!("{usage}"),
        None => {
            run(day, 1, path);
            run(day, 2, path);
        }
    }
}
