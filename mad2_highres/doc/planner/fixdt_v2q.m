function fixdt_v2q(v, qmin, qmax, vmin, vmax)
scale = (vmax - vmin) / (qmax - qmin + 1)
base = -qmin * scale + vmin
q = floor((v - base) / scale)
vfromq = q * scale + base
end