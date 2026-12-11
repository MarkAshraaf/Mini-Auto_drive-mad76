function[r]=nl_ekreg_fkt(kT0,kT1,kT2,kk0,kk1,kk2,p11,pL,w,x)

r=((p11*x+x/(kT0+kT1*exp(kT2*pL)))*(kT0+kT1*exp(kT2*pL)))/(kk0+kk1*exp(kk2*...
pL))-(p11*w*(kT0+kT1*exp(kT2*pL)))/(kk0+kk1*exp(kk2*pL));