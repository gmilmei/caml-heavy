
let beziers (p1,p2,p3,p4)=
  let sk = make_sketch [
             seg[p1;p2;p3;p4];
             curve(p1,p2,p3,p4)]
in show_sketchf sk;;

