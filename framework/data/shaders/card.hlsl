// Character atlas: r = luminance, g = cutout coverage. The background falls away towards the caption.
float4 effect(Px i) {
    float3 tex=tex0.Sample(linearClamp,i.uv).rgb;
    float opacity=tex.g*lerp(1-smoothstep(.03,1,i.uv.y),1,p[0].x);
    return float4(tex.rrr,1)*opacity;
}
