#[allow(unused_imports)]
use crate::util::*;

const WAYPOINTS: &[u8] = b"roygbv";
const LOOP_SIZE: usize = WAYPOINTS.len();

fn position(waypoint: u8) -> usize {
    WAYPOINTS
        .iter()
        .position(|&w| w == waypoint)
        .unwrap_or_else(|| panic!("unknown waypoint {:?}", waypoint as char))
}

fn steps(from: u8, to: u8) -> u64 {
    let d = (position(to) + LOOP_SIZE - position(from)) % LOOP_SIZE;
    if d == 0 { LOOP_SIZE as u64 } else { d as u64 }
}

struct Walker {
    at: u8,
    total: u64,
}

impl Walker {
    fn new() -> Self {
        Walker { at: b'r', total: 0 }
    }

    fn visit(&mut self, next: u8) {
        self.total += steps(self.at, next);
        self.at = next;
    }
}

pub fn part1(input: &str) -> String {
    let mut walker = Walker::new();
    for program in input.lines() {
        for instruction in program.bytes() {
            walker.visit(instruction);
        }
    }
    walker.total.to_string()
}

pub fn part2(input: &str) -> String {
    let backwards_from_r = |&w: &u8| (LOOP_SIZE - position(w)) % LOOP_SIZE;

    let mut walker = Walker::new();
    for program in input.lines() {
        let mut sorted = program.as_bytes().to_vec();
        sorted.sort_unstable_by_key(backwards_from_r);
        for instruction in sorted {
            walker.visit(instruction);
        }
    }
    walker.total.to_string()
}

#[cfg(test)]
mod tests {
    use super::*;

    const EXAMPLE: &str = "";

    #[test]
    #[ignore = "fill in EXAMPLE and expected answer"]
    fn part1_example() {
        assert_eq!(part1(EXAMPLE), "");
    }

    #[test]
    #[ignore = "fill in EXAMPLE and expected answer"]
    fn part2_example() {
        assert_eq!(part2(EXAMPLE), "");
    }
}
