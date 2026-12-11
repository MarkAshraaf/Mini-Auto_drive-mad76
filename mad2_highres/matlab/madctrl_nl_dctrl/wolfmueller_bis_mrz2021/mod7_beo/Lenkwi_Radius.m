function[delta,r]=Lenkwi_Radius(P_p_l,P_p_rearaxle_1,u2)

delta=u2;

r=abs(P_p_rearaxle_1^2+P_p_l^2/tan(u2^2))^(1/2);