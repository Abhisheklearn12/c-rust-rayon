// This is the library for this particular file.

// lib.rs
use rayon::prelude::*;

/// Square each element and sum in parallel
#[unsafe(no_mangle)]
pub extern "C" fn parallel_square_sum(ptr: *const i32, len: usize) -> i32 {
    let slice = unsafe { std::slice::from_raw_parts(ptr, len) };
    slice
        .par_iter() // Parallel iterator
        .map(|x| x * x) // Square each element
        .sum() // Parallel sum
}

/// Parallel prefix sum (exclusive scan)
#[unsafe(no_mangle)]
pub extern "C" fn parallel_prefix_sum(ptr: *const i32, out_ptr: *mut i32, len: usize) {
    let slice = unsafe { std::slice::from_raw_parts(ptr, len) };
    let out_slice = unsafe { std::slice::from_raw_parts_mut(out_ptr, len) };

    // Use Rayon parallel iterator
    // Correct
    let mut acc = 0;
    for i in 0..len {
        out_slice[i] = acc;
        acc += slice[i];
    }
}

/// Compute max in parallel
#[unsafe(no_mangle)]
pub extern "C" fn parallel_max(ptr: *const i32, len: usize) -> i32 {
    let slice = unsafe { std::slice::from_raw_parts(ptr, len) };
    slice.par_iter().cloned().max().unwrap_or(i32::MIN)
}
