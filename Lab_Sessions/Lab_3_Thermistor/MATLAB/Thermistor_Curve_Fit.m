clc,clear,close

T=273.15:5:373.15;
R=[30246,24026,28324,14791,9630,10750,8660,6862,5589,3427,4344,2824,887,3293,1293,1654,2194,1324,1303,916,977];

ft = fittype('R0*exp(Beta*(1/T-1/298))','dependent',{'R'},'independent',{'T'},'coefficients',{'R0','Beta'});

f = fit(T',R',ft)

plot(f,T,R)