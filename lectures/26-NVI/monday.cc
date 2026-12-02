export module monday;
import mwf;

export class Monday: public MWF {
    void today() const override;
    void tutorials() const override;
    void clubs() const override;
};
