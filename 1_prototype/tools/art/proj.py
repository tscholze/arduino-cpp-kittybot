import math
def basis(yaw, pitch):
    d = (math.sin(yaw)*math.cos(pitch), math.cos(yaw)*math.cos(pitch), -math.sin(pitch))
    up = (0,0,1)
    r = (d[1]*up[2]-d[2]*up[1], d[2]*up[0]-d[0]*up[2], d[0]*up[1]-d[1]*up[0])
    n = math.sqrt(sum(x*x for x in r)); r = tuple(x/n for x in r)
    u = (r[1]*d[2]-r[2]*d[1], r[2]*d[0]-r[0]*d[2], r[0]*d[1]-r[1]*d[0])
    return d, r, u
def make(cam, W, H, s):
    d, r, u = basis(cam["yaw"], cam["pitch"]); T = cam["target"]
    def P(p):
        q = [p[i]-T[i] for i in range(3)]
        return (W/2 + s*sum(q[i]*r[i] for i in range(3)), H/2 - s*sum(q[i]*u[i] for i in range(3)))
    return P
