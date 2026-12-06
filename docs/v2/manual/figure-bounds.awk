# Preserve the historical figure crop rather than substituting its EPS box.
{ value[NR] = $1 + 0 }
END {
    if (NR != 4 || value[3] <= value[1] || value[4] <= value[2]) exit 1
    printf "<< /PageSize [%.8f %.8f] /PageOffset [%.8f %.8f] >> setpagedevice\n", \
           value[3]-value[1], value[4]-value[2], -value[1], -value[2]
}
