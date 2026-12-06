echo_values false;;

let p= make_default_frame_picture {xmin=100;xmax=200;ymin=100;ymax=200};;

let p0 = set_ports p (one_port({xc=100;yc=100},{xc=100;yc=200}),
                     one_port({xc=200;yc=110},{xc=200;yc=190}));;

let p1= attach_pictures (p0,p0) ([],[]);;
let p2= attach_pictures (p1,p0) ([],[]);;

let P =set_ports p 
   (one_port ({xc=100;yc=100},{xc=100;yc=200})
   ,(ports [("a",one_port({xc=100;yc=190},{xc=100;yc=110}));
            ("b",one_port({xc=190;yc=200},{xc=110;yc=200}));
            ("c",one_port({xc=200;yc=110},{xc=200;yc=190}));
            ("d",one_port({xc=110;yc=100},{xc=190;yc=100}))]));;
let P01= attach_pictures (P,P) (["a"],[]);;
let P02= attach_pictures (P01,P) (["b"],[]);;
let P03= attach_pictures (P02,P) (["c"],[]);;
let P0= attach_pictures (P03,P) (["d"],[]);;

let P11= attach_pictures (P0,P) (["a";"c"],[]);;
let P12= attach_pictures (P11,P) (["b";"c"],[]);;
let P13= attach_pictures (P12,P) (["c";"c"],[]);;
let P1= attach_pictures (P13,P) (["d";"c"],[]);;


echo_values true;;
