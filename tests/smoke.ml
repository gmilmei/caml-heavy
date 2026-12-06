(* Compiled and executed by the historical Caml Heavy compiler. *)
#standard arith true;;
let linux_answer = 6 * 7;;
let linux_add x = fun y -> x + y;;
let linux_closure = linux_add 19;;
let linux_captured = linux_closure 23;;
let rec linux_fact n = if n = 0 then 1 else n * linux_fact (n - 1);;
let linux_factorial = linux_fact 5;;
let linux_big = add_num (num_of_string "12345678901234567890", num_of_string "10");;
let linux_mapped = map (fun x -> x + 1) [1; 2; 3];;
exception linux_probe of int;;
let linux_caught = try raise (linux_probe 42) with linux_probe n -> n;;
type linux_tree = Linux_leaf of int | Linux_node of linux_tree * linux_tree;;
let rec linux_sum = function
    Linux_leaf n -> n
  | Linux_node (a,b) -> linux_sum a + linux_sum b;;
let linux_tree_result = linux_sum (Linux_node (Linux_leaf 19, Linux_leaf 23));;
