
echo_values false;;

module escher_letter_basic_pictures
using
type point = {xc:num;yc:num};
type geom_element =
  seg of point list
| arc of point * num * num * num   
      (* center,radius,start_angle,end_angle*)
| curve of point * point * point * point ;
type sketch;
value make_sketch: geom_element list -> sketch;;

let skp = make_sketch [
seg [{xc=0.40;yc=0.25};{xc=0.40;yc=0.75};
     {xc=0.60;yc=0.75};{xc=0.60;yc=0.50};
     {xc=0.40;yc=0.50}]];;

let skq = make_sketch [
seg [{xc=0.40;yc=0.25};{xc=0.40;yc=0.75};
     {xc=0.60;yc=0.75};{xc=0.60;yc=0.25};
     {xc=0.40;yc=0.25}];
seg [ {xc=0.50;yc= 0.40}; {xc=0.60;yc=0.10}]];;


let skr = make_sketch [
seg [{xc=0.40;yc=0.25};{xc=0.40;yc=0.75};
     {xc=0.60;yc=0.75};{xc=0.60;yc=0.50};
     {xc=0.40;yc=0.50}];
seg [ {xc=0.50;yc= 0.50}; {xc=0.60;yc=0.25}]];;

let sks = make_sketch [
seg [{xc=0.40;yc=0.25};{xc=0.60;yc=0.25};
     {xc=0.60;yc=0.50};{xc=0.40;yc=0.50};
     {xc=0.40;yc=0.75};{xc=0.60;yc= 0.75}]];;




end module
with
value skp and skq and skr and sks;;

echo_values true;;
