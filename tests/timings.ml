(* The original profiler uses both GCTIME and CONS-COUNT. *)
#load "lib/caml/timings";;
let rec timings_list n = if n = 0 then [] else n :: timings_list (n - 1);;
timings "timings_list";;
let timings_answer = length (timings_list 42);;
let timings_fail n = if n = 0 then failwith "timings probe" else timings_list n;;
timings "timings_fail";;
let timings_recovered = try timings_fail 0; 0 with _ -> length (timings_list 42);;
gc false;;
let timings_after_gc = length (timings_list 42);;
timers false;;
