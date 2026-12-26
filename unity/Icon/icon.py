# original artwork: an arena ring cut by one stroke
import cairocffi as c,math
def draw(n,bg,fg,out,scale=1.0):
    s=c.ImageSurface(c.FORMAT_ARGB32,n,n); x=c.Context(s); x.scale(n/108,n/108)
    if bg:
        g=c.LinearGradient(0,0,108,108); g.add_color_stop_rgb(0,.10,.04,.18); g.add_color_stop_rgb(1,.03,.02,.07); x.set_source(g); x.paint()
    if fg:
        x.translate(54,54); x.scale(scale,scale); x.push_group()
        g=c.LinearGradient(-24,-24,24,24); g.add_color_stop_rgb(0,1,.42,.90); g.add_color_stop_rgb(1,.78,.08,.72)
        x.set_source(g); x.set_line_width(6.5); x.arc(0,0,21,0,2*math.pi); x.stroke()
        x.set_operator(c.OPERATOR_CLEAR); x.rotate(-math.pi/4); x.set_line_width(12); x.move_to(-40,0); x.line_to(40,0); x.stroke()
        x.set_operator(c.OPERATOR_OVER); x.set_source_rgb(1,.96,.99); x.move_to(-31,0); x.curve_to(-10,-3.6,14,-3.2,33,0); x.curve_to(14,2.2,-10,2.4,-31,0); x.fill()
        x.pop_group_to_source(); x.paint()
    s.write_to_png(out)
draw(432,1,0,'icon/back.png'); draw(432,0,1,'icon/front.png'); draw(512,1,1,'icon/icon.png',1.35)
