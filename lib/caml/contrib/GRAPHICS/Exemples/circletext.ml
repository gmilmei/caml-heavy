let Pi = acos (-1);;

let circletexttop fnt  str ce radius =
  let l= text_width fnt str
  in
    if l >= 2*Pi*radius
       then failwith "text is longer than circumference"
       else let start_angle = (Pi/2) + l/(2*radius)
            and ll= explode str
             in
               let  al = start_angle:: (rev (tl (snd
                        (it_list (fun (a,l) w -> let aa = a-w/radius
                                                 in  (aa, aa::l))
                               (start_angle,[]) 
                               (map (text_width fnt) ll)))))
              and mkp  (s,a) =
                let T = rotation ce ((a-Pi/2)*180/Pi)
                 in transform_picture T
                   (make_text_picture {xc=ce.xc;yc=ce.yc+radius} 
                                      s 
                                      fnt
                                      (gra 0))
                      
              in
                 join_picture_list
                    (map mkp (combine (ll,al)));;

let circletextbottom fnt  str ce radius =
  let l= text_width fnt str
  in
    if l >= 2*Pi*radius
       then failwith "text is longer than circumference"
       else let start_angle = (-Pi/2) - l/(2*radius)
            and ll= explode str
             in
               let  al = start_angle::(rev (tl (snd
                        (it_list (fun (a,l) w -> let aa = a+w/radius
                                                 in  (aa, aa::l))
                               (start_angle,[]) 
                               (map (text_width fnt) ll)))))
              and mkp  (s,a) =
                let T = rotation ce ((a+Pi/2)*180/Pi)
                 in transform_picture T
                   (make_text_picture {xc=ce.xc;yc=ce.yc-radius} 
                                      s 
                                      fnt
                                      (gra 0))
                      
              in
                 join_picture_list
                    (map mkp (combine (ll,al)));;


let dp=display_picture;;
let ctt=circletexttop;;
let ctb=circletextbottom;;
let hel= make_font "Helvetica" 12;;
let ce= {xc=150;yc=150};;
let str1 = "It's fun writing text on a circle";;
let str2 = "in both directions";;

let p1= ctt hel str1 ce 50;;
let p2= ctb hel str2 ce 50;;

