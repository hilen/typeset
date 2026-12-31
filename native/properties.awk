BEGIN {
    names["Default_Ignorable_Code_Point"] = "ignored"
    names["Emoji_Presentation"] = "emoji"
    names["White_Space"] = "space"
}
{
    sub(/#.*/, "")
    gsub(/[[:space:]]/, "")
    split($0, fields, ";")
    if (!(fields[2] in names)) next
    n = split(fields[1], range, /\.\./)
    name = names[fields[2]]
    rows[name] = rows[name] sprintf("{0x%s,0x%s},\n", range[1], range[n])
}
END {
    for (i = 1; i <= 3; i++) {
        name = (i == 1 ? "ignored" : i == 2 ? "emoji" : "space")
        if (!rows[name]) exit 1
        printf "static const TsRange ts_%s_ranges[] = {\n%s};\n", name, rows[name]
    }
}
