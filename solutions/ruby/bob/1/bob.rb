class Bob
  def hey(phrase)
    return "Fine. Be that way!" if phrase.nil? or phrase.gsub(/\s/, "").empty?

    if phrase.gsub(/[\W0-9]/, "") =~ /\A[A-Z]+\Z/
      return "Whoa, chill out!"
    end

    if phrase =~ /\?\Z/
      return "Sure."
    end

    "Whatever."
  end
end