(* Exercise the original library, which calls GCTIME directly. *)
#load "lib/caml/timing";;
let timing_add x = x + 1;;
timing "timing_add";;
let timing_answer = timing_add 41;;
let timing_raise x = if x = 0 then failwith "timing probe" else x;;
timing "timing_raise";;
let timing_recovered = try timing_raise 0 with _ -> timing_add 41;;
timer false;;
