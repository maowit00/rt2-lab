
#set text(lang: "de", size: 11pt)

#set page(paper: "a4")

#set document(
  title: [RT2 Lab2],
  author: "o-manoli",
  date: datetime.today()
)

#set page(
  header: stack(
    dir: ttb,
    spacing: 0.5em,
    grid(
      columns: (1fr, 2fr),
      align(left)[Labor Regelungstechnik 2],
      align(right)[
        VB7 WOK eines PI-Positionsregelkreises,
        Motorboard - Teil 2
      ]
    ),
    line(length: 100%, stroke: 0.5pt)
  )
)

// - -- - -- - -- - -- - -- - -- - --

#let dual-figure-page(fig1, fig2) = layout(size => {

  let cell-height = (size.height - 1cm) / 2

  grid(
    columns: (1fr),
    rows: (cell-height, cell-height),
    gutter: 1cm,

    align(center + horizon)[
      #fig1
    ],

    align(center + horizon)[
      #fig2
    ],
  )
})

// - -- - -- - -- - -- - -- - -- - --

#dual-figure-page(
  figure(
    image("WOK_PI_12.5.svg"),
    caption: [
      Wurzelortskurve des Positionsregelkreises
        mit PI-Lageregler
      $T_("npos")$ = $12.5$ = $0.080 "sec"$
    ]
  ),
  figure(
    image("WOK_PI_25.svg"),
    caption: [
      Wurzelortskurve des Positionsregelkreises
        mit PI-Lageregler
      $T_("npos")$ = $25$ = $0.040 "sec"$
    ]
  )
)
