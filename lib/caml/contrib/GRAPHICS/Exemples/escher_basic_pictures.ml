
echo_values false;;

module escher_basic_pictures
using
type point = {xc:num;yc:num};
type geom_element =
  seg of point list
| arc of point * num * num * num   
        (* center,radius,start_angle,end_angle*)
| curve of point * point * point * point
        (* start,control1,control2,end *);
type sketch;
value make_sketch: geom_element list -> sketch;;

let skp = make_sketch [
seg [{xc=0;yc=0.8125};{xc=0;yc=0.5}];
seg [{xc=0;yc=0.8125};{xc=0.1875;yc=0.75}];
seg [{xc=0.75;yc=0};{xc=0.8125;yc=6.25e-2}];
seg [{xc=0.1875;yc=0.75};{xc=0;yc=0.5}];
seg [{xc=0.375;yc=1};{xc=0.25;yc=0.75}];
seg [{xc=0.25;yc=0.6875};{xc=0.4375;yc=0.625}];
seg [{xc=0.25;yc=0.6875};{xc=0.25;yc=0.375}];
seg [{xc=0.4375;yc=0.625};{xc=0.25;yc=0.375}];
seg [{xc=0.6875;yc=1};{xc=0.625;yc=0.75}];
seg [{xc=0.6875;yc=1};{xc=0.875;yc=0.875}];
seg [{xc=0.875;yc=0.875};{xc=1;yc=0.875}];
seg [{xc=0.625;yc=0.75};{xc=0.8125;yc=0.6875}];
seg [{xc=0.8125;yc=0.6875};{xc=1;yc=0.75}];
seg [{xc=0.625;yc=0.75};{xc=0.5;yc=0.5}];
seg [{xc=0.5625;yc=0.625};{xc=0.75;yc=0.5625}];
seg [{xc=0.75;yc=0.5625};{xc=1;yc=0.625}];
seg [{xc=0.5;yc=0.5};{xc=0.75;yc=0.4375}];
seg [{xc=0.75;yc=0.4375};{xc=1;yc=0.5}];
seg [{xc=0.5;yc=0.5};{xc=0.25;yc=0.1875}];
seg [{xc=0.25;yc=0.1875};{xc=0;yc=0}];
seg [{xc=0.5;yc=0.25};{xc=1;yc=0.375}];
seg [{xc=1;yc=0.25};{xc=0.75;yc=0.25}];
seg [{xc=0.75;yc=0.25};{xc=0.5;yc=0}];
seg [{xc=0.5;yc=0};{xc=0.375;yc=6.25e-2}];
seg [{xc=0.375;yc=6.25e-2};{xc=0;yc=0}];
seg [{xc=0.625;yc=0};{xc=0.75;yc=0.125}];
seg [{xc=0.75;yc=0.125};{xc=1;yc=0.1875}];
seg [{xc=1;yc=0.125};{xc=0.8125;yc=6.25e-2}];
seg [{xc=1;yc=6.25e-2};{xc=0.875;yc=0}]
];;


let skq = make_sketch [
seg [{xc=0;yc=0};{xc=0;yc=0.25}];
seg [{xc=0;yc=0.5};{xc=0;yc=1}];
seg [{xc=0;yc=1};{xc=0.5;yc=1}];
seg [{xc=0.75;yc=1};{xc=1;yc=1}];
seg [{xc=0.125;yc=1};{xc=0.25;yc=0.6875}];
seg [{xc=0.25;yc=1};{xc=0.375;yc=0.6875}];
seg [{xc=0.375;yc=1};{xc=0.5;yc=0.6875}];
seg [{xc=0.5;yc=1};{xc=0.625;yc=0.625}];
seg [{xc=0.25;yc=0.6875};{xc=0.25;yc=0.5625}];
seg [{xc=0.375;yc=0.6875};{xc=0.375;yc=0.5625}];
seg [{xc=0.5;yc=0.6875};{xc=0.5;yc=0.5}];
seg [{xc=0.625;yc=0.625};{xc=0.625;yc=0.4375}];
seg [{xc=0.625;yc=1};{xc=0.875;yc=0.3125}];
seg [{xc=0.75;yc=1};{xc=0.8125;yc=0.75}];
seg [{xc=0.8125;yc=1};{xc=1;yc=0.625}];
seg [{xc=0.875;yc=1};{xc=1;yc=0.75}];
seg [{xc=0.9375;yc=1};{xc=1;yc=0.875}];
seg [{xc=0;yc=0.25};{xc=0.1875;yc=0.1875}];
seg [{xc=0;yc=0.375};{xc=0.4375;yc=0.3125}];
seg [{xc=0;yc=0.5};{xc=0.25;yc=0.5625}];
seg [{xc=0.125;yc=0};{xc=0.1875;yc=0.1875}];
seg [{xc=0.1875;yc=0.1875};{xc=0.3125;yc=0.125}];
seg [{xc=0.3125;yc=0.125};{xc=0.25;yc=0}];
seg [{xc=0.3125;yc=0.125};{xc=0.4375;yc=6.25e-2}];
seg [{xc=0.4375;yc=6.25e-2};{xc=0.5;yc=0}];
seg [{xc=0.5;yc=6.25e-2};{xc=0.6875;yc=6.25e-2}];
seg [{xc=0.6875;yc=6.25e-2};{xc=0.5625;yc=0.1875}];
seg [{xc=0.5625;yc=0.1875};{xc=0.5;yc=6.25e-2}];
seg [{xc=0.5625;yc=0.25};{xc=0.75;yc=0.25}];
seg [{xc=0.75;yc=0.25};{xc=0.625;yc=0.375}];
seg [{xc=0.625;yc=0.375};{xc=0.5625;yc=0.25}];
seg [{xc=1;yc=0};{xc=0.75;yc=0.375}];
seg [{xc=0.375;yc=0};{xc=0.4375;yc=6.25e-2}];
seg [{xc=0.75;yc=0.375};{xc=0.375;yc=0.5625}];
seg [{xc=0.375;yc=0.5625};{xc=0.25;yc=0.5625}];
seg [{xc=1;yc=0};{xc=0.9375;yc=0.375}];
seg [{xc=0.9375;yc=0.375};{xc=1;yc=0.5}];
seg [{xc=1;yc=0.5};{xc=0.8125;yc=0.75}]
];;


let skr = make_sketch[
seg [{xc=0.5;yc=0.5};{xc=0.125;yc=0.25}];
seg [{xc=0.125;yc=0.25};{xc=0;yc=0}];
seg [{xc=0;yc=0.5};{xc=0.125;yc=0.25}];
seg [{xc=0;yc=0.25};{xc=6.25e-2;yc=0.125}];
seg [{xc=0;yc=1};{xc=0.5;yc=0.5}];
seg [{xc=0;yc=0.75};{xc=0.3125;yc=0.375}];
seg [{xc=6.25e-2;yc=0.9375};{xc=0.25;yc=1}];
seg [{xc=0.125;yc=0.875};{xc=0.5;yc=1}];
seg [{xc=0.1875;yc=0.8125};{xc=0.5;yc=0.875}];
seg [{xc=0.3125;yc=0.6875};{xc=0.75;yc=0.8125}];
seg [{xc=0.5;yc=0.875};{xc=0.75;yc=1}];
seg [{xc=0.75;yc=0.8125};{xc=1;yc=1}];
seg [{xc=0.5;yc=0.5};{xc=0.875;yc=0.625}];
seg [{xc=1;yc=0.625};{xc=0.6875;yc=0.375}];
seg [{xc=0.6875;yc=0.375};{xc=0.375;yc=0}];
seg [{xc=1;yc=0.5};{xc=0.75;yc=0.25}];
seg [{xc=1;yc=0.75};{xc=0.875;yc=0.625}];
seg [{xc=0.75;yc=0.25};{xc=0.6875;yc=0}];
seg [{xc=0.75;yc=0.25};{xc=1;yc=0}];
seg [{xc=1;yc=0.375};{xc=0.8125;yc=0.1875}];
seg [{xc=1;yc=0.25};{xc=0.875;yc=0.125}];
seg [{xc=1;yc=0.125};{xc=0.9375;yc=6.25e-2}]
];;

let sks = make_sketch [
seg [{xc=0;yc=1};{xc=0.25;yc=0.875}];
seg [{xc=0.125;yc=0.9375};{xc=0;yc=0.75}];
seg [{xc=0.25;yc=0.875};{xc=0.5;yc=0.875}];
seg [{xc=0.5;yc=0.875};{xc=1;yc=1}];
seg [{xc=1;yc=1};{xc=0.625;yc=0.75}];
seg [{xc=0.625;yc=0.75};{xc=0.5;yc=0.625}];
seg [{xc=0;yc=0.625};{xc=0.4375;yc=0.75}];
seg [{xc=0;yc=0.5};{xc=0.5;yc=0.625}];
seg [{xc=0;yc=0.375};{xc=0.4375;yc=0.5}];
seg [{xc=0;yc=0.25};{xc=0.4375;yc=0.375}];
seg [{xc=0;yc=0.125};{xc=0.4375;yc=0.1875}];
seg [{xc=0.5;yc=0.625};{xc=0.4375;yc=0.5}];
seg [{xc=0.4375;yc=0.5};{xc=0.4375;yc=0.1875}];
seg [{xc=0.4375;yc=0.1875};{xc=0.5;yc=0}];
seg [{xc=0.625;yc=0};{xc=0.6875;yc=0.375}];
seg [{xc=0.75;yc=0};{xc=0.8125;yc=0.1875}];
seg [{xc=0.8125;yc=0.1875};{xc=0.9375;yc=0.4375}];
seg [{xc=0.9375;yc=0.4375};{xc=1;yc=0.5}];
seg [{xc=1;yc=0.125};{xc=0.8125;yc=0.1875}];
seg [{xc=1;yc=0.25};{xc=0.875;yc=0.3125}];
seg [{xc=1;yc=0.375};{xc=0.9375;yc=0.4375}];
seg [{xc=0.75;yc=0.5625};{xc=0.75;yc=0.75}];
seg [{xc=0.75;yc=0.75};{xc=0.625;yc=0.625}];
seg [{xc=0.625;yc=0.625};{xc=0.75;yc=0.5625}];
seg [{xc=0.8125;yc=0.5625};{xc=0.9375;yc=0.5}];
seg [{xc=0.9375;yc=0.5};{xc=0.9375;yc=0.6875}];
seg [{xc=0.9375;yc=0.6875};{xc=0.8125;yc=0.5625}]
];;

end module
with
value skp and skq and skr and sks;;

echo_values true;;
