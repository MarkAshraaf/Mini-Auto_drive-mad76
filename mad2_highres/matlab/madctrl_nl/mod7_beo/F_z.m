function[F_z,F_rS]=F_z(P_p_l,P_p_m,P_p_Bf,P_p_Cf,P_p_Df,P_p_Br,P_p_Cr,P_p_Dr,P_p_rearaxle_1,P_p_frontaxle_1,u2,x1,x5,x6)

F_z=(P_p_m*x1^2)/abs(P_p_rearaxle_1^2+P_p_l^2/tan(u2^2))^(1/2);

F_rS=-(P_p_Dr*P_p_rearaxle_1*sin(P_p_Cr*atan(P_p_Br*atan2(x6-P_p_rearaxle_1*...
x5,x1)))-P_p_Df*P_p_frontaxle_1*sin(P_p_Cf*atan(P_p_Bf*(u2-atan2(x6+P_p_frontaxle_1*...
x5,x1)))))/(P_p_rearaxle_1+P_p_frontaxle_1);