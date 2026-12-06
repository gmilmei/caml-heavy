#use "circletext";;

echo_values false;;
let sk = make_sketch [arc({xc=250.0;yc=400.0},200.0,0.0,360.0)];;
let p= make_fill_picture(nzfill,gra 0) sk;;

let P= set_picture_interfaces p 
           (one_port({xc=425.0 ;yc=505.0 },{xc=425.0 ;yc=395.0 }),
            one_port({xc=425.0 ;yc=500.0 },{xc=425.0 ;yc=400.0 }));;


let P'= 
        (circletexttop (make_font "Helvetica" 30)
                        "Graphics  in  Caml" {xc=250;yc=400} 170)
        JPICT
        (circletextbottom (make_font "Helvetica" 30)
                        "A proposal" {xc=250;yc=400} 170)


;;

let P''=         (change_color_picture (gra 0.8) P);;

let cl = (map (fun n -> change_color_picture (gra n) P)
             [0;0.1;0.2;0.3;0.4;0.5;0.6;0.7]) @ [P'' JPICT P'];;

let C = it_list (fun p1 p2 -> p2 APICT p1)
                (hd cl)
                (tl cl);;

let C' = it_list (fun p1 p2 -> p1 APICT p2)
                (hd cl)
                (tl cl);;

