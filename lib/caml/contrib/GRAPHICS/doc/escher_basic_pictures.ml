
echo_values false;;

module escher_basic_pictures
using
type point = {xc:float;yc:float};
type geom_element =
  Seg of point list
| Arc of point * float * float * float   
        (* center,radius,start_angle,end_angle*)
| Curve of point * point * point * point
        (* start,control1,control2,end *);
type sketch;
value make_sketch: geom_element list -> sketch;;

let skp = make_sketch [
Seg [{xc=0.0;yc=0.8125};{xc=0.0;yc=0.5}];
Seg [{xc=0.0;yc=0.8125};{xc=0.1875;yc=0.75}];
Seg [{xc=0.75;yc=0.0};{xc=0.8125;yc=6.25e-2}];
Seg [{xc=0.1875;yc=0.75};{xc=0.0;yc=0.5}];
Seg [{xc=0.375;yc=1.0};{xc=0.25;yc=0.75}];
Seg [{xc=0.25;yc=0.6875};{xc=0.4375;yc=0.625}];
Seg [{xc=0.25;yc=0.6875};{xc=0.25;yc=0.375}];
Seg [{xc=0.4375;yc=0.625};{xc=0.25;yc=0.375}];
Seg [{xc=0.6875;yc=1.0};{xc=0.625;yc=0.75}];
Seg [{xc=0.6875;yc=1.0};{xc=0.875;yc=0.875}];
Seg [{xc=0.875;yc=0.875};{xc=1.0;yc=0.875}];
Seg [{xc=0.625;yc=0.75};{xc=0.8125;yc=0.6875}];
Seg [{xc=0.8125;yc=0.6875};{xc=1.0;yc=0.75}];
Seg [{xc=0.625;yc=0.75};{xc=0.5;yc=0.5}];
Seg [{xc=0.5625;yc=0.625};{xc=0.75;yc=0.5625}];
Seg [{xc=0.75;yc=0.5625};{xc=1.0;yc=0.625}];
Seg [{xc=0.5;yc=0.5};{xc=0.75;yc=0.4375}];
Seg [{xc=0.75;yc=0.4375};{xc=1.0;yc=0.5}];
Seg [{xc=0.5;yc=0.5};{xc=0.25;yc=0.1875}];
Seg [{xc=0.25;yc=0.1875};{xc=0.0;yc=0.0}];
Seg [{xc=0.5;yc=0.25};{xc=1.0;yc=0.375}];
Seg [{xc=1.0;yc=0.25};{xc=0.75;yc=0.25}];
Seg [{xc=0.75;yc=0.25};{xc=0.5;yc=0.0}];
Seg [{xc=0.5;yc=0.0};{xc=0.375;yc=6.25e-2}];
Seg [{xc=0.375;yc=6.25e-2};{xc=0.0;yc=0.0}];
Seg [{xc=0.625;yc=0.0};{xc=0.75;yc=0.125}];
Seg [{xc=0.75;yc=0.125};{xc=1.0;yc=0.1875}];
Seg [{xc=1.0;yc=0.125};{xc=0.8125;yc=6.25e-2}];
Seg [{xc=1.0;yc=6.25e-2};{xc=0.875;yc=0.0}]
];;


let skq = make_sketch [
Seg [{xc=0.0;yc=0.0};{xc=0.0;yc=0.25}];
Seg [{xc=0.0;yc=0.5};{xc=0.0;yc=1.0}];
Seg [{xc=0.0;yc=1.0};{xc=0.5;yc=1.0}];
Seg [{xc=0.75;yc=1.0};{xc=1.0;yc=1.0}];
Seg [{xc=0.125;yc=1.0};{xc=0.25;yc=0.6875}];
Seg [{xc=0.25;yc=1.0};{xc=0.375;yc=0.6875}];
Seg [{xc=0.375;yc=1.0};{xc=0.5;yc=0.6875}];
Seg [{xc=0.5;yc=1.0};{xc=0.625;yc=0.625}];
Seg [{xc=0.25;yc=0.6875};{xc=0.25;yc=0.5625}];
Seg [{xc=0.375;yc=0.6875};{xc=0.375;yc=0.5625}];
Seg [{xc=0.5;yc=0.6875};{xc=0.5;yc=0.5}];
Seg [{xc=0.625;yc=0.625};{xc=0.625;yc=0.4375}];
Seg [{xc=0.625;yc=1.0};{xc=0.875;yc=0.3125}];
Seg [{xc=0.75;yc=1.0};{xc=0.8125;yc=0.75}];
Seg [{xc=0.8125;yc=1.0};{xc=1.0;yc=0.625}];
Seg [{xc=0.875;yc=1.0};{xc=1.0;yc=0.75}];
Seg [{xc=0.9375;yc=1.0};{xc=1.0;yc=0.875}];
Seg [{xc=0.0;yc=0.25};{xc=0.1875;yc=0.1875}];
Seg [{xc=0.0;yc=0.375};{xc=0.4375;yc=0.3125}];
Seg [{xc=0.0;yc=0.5};{xc=0.25;yc=0.5625}];
Seg [{xc=0.125;yc=0.0};{xc=0.1875;yc=0.1875}];
Seg [{xc=0.1875;yc=0.1875};{xc=0.3125;yc=0.125}];
Seg [{xc=0.3125;yc=0.125};{xc=0.25;yc=0.0}];
Seg [{xc=0.3125;yc=0.125};{xc=0.4375;yc=6.25e-2}];
Seg [{xc=0.4375;yc=6.25e-2};{xc=0.5;yc=0.0}];
Seg [{xc=0.5;yc=6.25e-2};{xc=0.6875;yc=6.25e-2}];
Seg [{xc=0.6875;yc=6.25e-2};{xc=0.5625;yc=0.1875}];
Seg [{xc=0.5625;yc=0.1875};{xc=0.5;yc=6.25e-2}];
Seg [{xc=0.5625;yc=0.25};{xc=0.75;yc=0.25}];
Seg [{xc=0.75;yc=0.25};{xc=0.625;yc=0.375}];
Seg [{xc=0.625;yc=0.375};{xc=0.5625;yc=0.25}];
Seg [{xc=1.0;yc=0.0};{xc=0.75;yc=0.375}];
Seg [{xc=0.375;yc=0.0};{xc=0.4375;yc=6.25e-2}];
Seg [{xc=0.75;yc=0.375};{xc=0.375;yc=0.5625}];
Seg [{xc=0.375;yc=0.5625};{xc=0.25;yc=0.5625}];
Seg [{xc=1.0;yc=0.0};{xc=0.9375;yc=0.375}];
Seg [{xc=0.9375;yc=0.375};{xc=1.0;yc=0.5}];
Seg [{xc=1.0;yc=0.5};{xc=0.8125;yc=0.75}]
];;


let skr = make_sketch[
Seg [{xc=0.5;yc=0.5};{xc=0.125;yc=0.25}];
Seg [{xc=0.125;yc=0.25};{xc=0.0;yc=0.0}];
Seg [{xc=0.0;yc=0.5};{xc=0.125;yc=0.25}];
Seg [{xc=0.0;yc=0.25};{xc=6.25e-2;yc=0.125}];
Seg [{xc=0.0;yc=1.0};{xc=0.5;yc=0.5}];
Seg [{xc=0.0;yc=0.75};{xc=0.3125;yc=0.375}];
Seg [{xc=6.25e-2;yc=0.9375};{xc=0.25;yc=1.0}];
Seg [{xc=0.125;yc=0.875};{xc=0.5;yc=1.0}];
Seg [{xc=0.1875;yc=0.8125};{xc=0.5;yc=0.875}];
Seg [{xc=0.3125;yc=0.6875};{xc=0.75;yc=0.8125}];
Seg [{xc=0.5;yc=0.875};{xc=0.75;yc=1.0}];
Seg [{xc=0.75;yc=0.8125};{xc=1.0;yc=1.0}];
Seg [{xc=0.5;yc=0.5};{xc=0.875;yc=0.625}];
Seg [{xc=1.0;yc=0.625};{xc=0.6875;yc=0.375}];
Seg [{xc=0.6875;yc=0.375};{xc=0.375;yc=0.0}];
Seg [{xc=1.0;yc=0.5};{xc=0.75;yc=0.25}];
Seg [{xc=1.0;yc=0.75};{xc=0.875;yc=0.625}];
Seg [{xc=0.75;yc=0.25};{xc=0.6875;yc=0.0}];
Seg [{xc=0.75;yc=0.25};{xc=1.0;yc=0.0}];
Seg [{xc=1.0;yc=0.375};{xc=0.8125;yc=0.1875}];
Seg [{xc=1.0;yc=0.25};{xc=0.875;yc=0.125}];
Seg [{xc=1.0;yc=0.125};{xc=0.9375;yc=6.25e-2}]
];;

let sks = make_sketch [
Seg [{xc=0.0;yc=1.0};{xc=0.25;yc=0.875}];
Seg [{xc=0.125;yc=0.9375};{xc=0.0;yc=0.75}];
Seg [{xc=0.25;yc=0.875};{xc=0.5;yc=0.875}];
Seg [{xc=0.5;yc=0.875};{xc=1.0;yc=1.0}];
Seg [{xc=1.0;yc=1.0};{xc=0.625;yc=0.75}];
Seg [{xc=0.625;yc=0.75};{xc=0.5;yc=0.625}];
Seg [{xc=0.0;yc=0.625};{xc=0.4375;yc=0.75}];
Seg [{xc=0.0;yc=0.5};{xc=0.5;yc=0.625}];
Seg [{xc=0.0;yc=0.375};{xc=0.4375;yc=0.5}];
Seg [{xc=0.0;yc=0.25};{xc=0.4375;yc=0.375}];
Seg [{xc=0.0;yc=0.125};{xc=0.4375;yc=0.1875}];
Seg [{xc=0.5;yc=0.625};{xc=0.4375;yc=0.5}];
Seg [{xc=0.4375;yc=0.5};{xc=0.4375;yc=0.1875}];
Seg [{xc=0.4375;yc=0.1875};{xc=0.5;yc=0.0}];
Seg [{xc=0.625;yc=0.0};{xc=0.6875;yc=0.375}];
Seg [{xc=0.75;yc=0.0};{xc=0.8125;yc=0.1875}];
Seg [{xc=0.8125;yc=0.1875};{xc=0.9375;yc=0.4375}];
Seg [{xc=0.9375;yc=0.4375};{xc=1.0;yc=0.5}];
Seg [{xc=1.0;yc=0.125};{xc=0.8125;yc=0.1875}];
Seg [{xc=1.0;yc=0.25};{xc=0.875;yc=0.3125}];
Seg [{xc=1.0;yc=0.375};{xc=0.9375;yc=0.4375}];
Seg [{xc=0.75;yc=0.5625};{xc=0.75;yc=0.75}];
Seg [{xc=0.75;yc=0.75};{xc=0.625;yc=0.625}];
Seg [{xc=0.625;yc=0.625};{xc=0.75;yc=0.5625}];
Seg [{xc=0.8125;yc=0.5625};{xc=0.9375;yc=0.5}];
Seg [{xc=0.9375;yc=0.5};{xc=0.9375;yc=0.6875}];
Seg [{xc=0.9375;yc=0.6875};{xc=0.8125;yc=0.5625}]
];;

end module
with
value skp and skq and skr and sks;;

echo_values true;;
