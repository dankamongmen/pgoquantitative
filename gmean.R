library(htmltools)
library(rvest)
library(ggplot2)
args <- commandArgs(trailingOnly=TRUE)
name = args[1]
src <- paste("../../out/gmean", args[2], ".dat.html", sep="")
raw <- read_html(src)
bigtable <- html_element(raw, "table")
df <- as.data.frame(html_table(bigtable))
main <- subset(df, Method == "Gmean" | Method == "GmeanLow")

rec <- subset(main, Form == name)
bulk <- sqrt(main[["MHP"]] * main[["EffD"]])
ourbulk <- sqrt(rec[["MHP"]] * rec[["EffD"]])
ourcp <- rec[["CP"]]
oureffa <- rec[["EffA"]]
ourgmean <- rec[["Gmean"]]
if(length(ourbulk) == 0){
  print("couldn't extract our bulk")
  quit("no", -1)
}

# will fail if there's no shadow form
shadname <- paste('Shadow', name, sep=" ")
shadrec <- subset(main, Form == shadname)
shadbulk <- sqrt(shadrec[["MHP"]] * shadrec[["EffD"]])
shadeffa <- shadrec[["EffA"]]
if(args[2] == "ML"){
  ourconf <- "15-15-15x50"
}else{
  ourconf <- rec[["IVxL"]]
}

ouralpha <- 0.1
ename = gsub('[% \\.\'-]', '', name)
# bulk vs EffA
p <- ggplot(data=main, aes(x=bulk, y = EffA, colour=(EffD*MHP*EffA))) +
  geom_point(alpha=ouralpha) +
  geom_point(x=ourbulk[[1]], y=oureffa[[1]], colour="black", size=3) +
  geom_point(x=ourbulk[[2]], y=oureffa[[2]], colour="black", size=3) +
  {if(length(shadbulk) != 0) geom_point(x=shadbulk[[1]], y=shadeffa[[1]], colour="purple", size=3)} +
  {if(length(shadbulk) != 0) geom_point(x=shadbulk[[2]], y=shadeffa[[2]], colour="purple", size=3)} +
  theme_minimal() +
  theme(legend.position="none",
        text=element_text(family="sans-serif"),
        axis.title=element_text(family="sans-serif")) +
  labs(title=paste(name, " (", ourconf, " CP ", ourcp, ") in ", args[2], sep=""), x="Bulk (sqrt(EffD*MHP))", y="EffA")
png(paste(paste("graphs/", ename, args[2], sep=""), ".png", sep=""))
print(p)
print("Did bulk vs EffA graph")

# bulk vs gmean
p <- ggplot(data=main, aes(x=bulk, y = Gmean, colour=(EffD*MHP*EffA))) +
  geom_point(alpha=ouralpha) +
  geom_point(x=ourbulk[[1]], y=ourgmean[[1]], colour="black", size=3) +
  geom_point(x=ourbulk[[2]], y=ourgmean[[2]], colour="black", size=3) +
  { if(length(shadbulk) != 0) geom_point(x=shadbulk[[1]], y=ourgmean[[1]], colour="purple", size=3) } +
  { if(length(shadbulk) != 0) geom_point(x=shadbulk[[2]], y=ourgmean[[2]], colour="purple", size=3) } +
  theme_minimal() +
  theme(legend.position="none",
        text=element_text(family="sans-serif"),
        axis.title=element_text(family="sans-serif")) +
  labs(title=paste(name, " (", ourconf, " CP ", ourcp, ") in ", args[2], sep=""), x="Bulk (sqrt(EffD*MHP))", y="Gmean")
png(paste(paste("graphs/", ename, args[2], sep=""), "Gmean.png", sep=""))
print(p)
print("Did bulk vs gmean graph")
