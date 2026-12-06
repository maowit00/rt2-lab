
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
      align(left)[Labor RT2: Motorboard - Teil 2],
      align(right)[
        Laboraufgabe 3: Blick unter die Maske `Regelkreis_ZD.slx`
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
    image("Sprungantwort_Drehzahlregelung_n.svg"),
    caption: [Sprungantwort Drehzahlregelung von $1000$ auf $3000$ $[U/min]$]
  ),
  figure(
    image("Sprungantwort_Drehzahlregelung_phi.svg"),
    caption: [Sprungantwort Drehzahlregelung von $1000$ auf $3000$ $[U/min]$]
  )
)

// - -- - -- - -- - -- - -- - -- - --

#dual-figure-page(
  figure(
    image("Sprungantwort_Positionregelung_n.svg"),
    caption: [Sprungantwort Positionregelung Sprung von $0$ auf $10$ $[U/min]$]
  ),
  figure(
    image("Sprungantwort_Positionregelung_phi.svg"),
    caption: [Sprungantwort Positionregelung Sprung von $0$ auf $10$ $[U]$]
  )
)

