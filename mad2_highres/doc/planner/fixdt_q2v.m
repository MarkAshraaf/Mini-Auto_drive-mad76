function fixdt_q2v(q, qmin, qmax, vmin, vmax)
scale = (vmax - vmin) / (qmax - qmin + 1)
base = -qmin * scale + vmin
v = (q + 0.5) * scale + base
qfromv = floor((v - base) / scale)
end