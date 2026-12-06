
echo_values false;;

let [P';Q';R';S'] = map (extend_picture_frame 0.2) [P;Q;R;S];;


let basics = quartet(P',Q',R',S');;


echo_values true;;
